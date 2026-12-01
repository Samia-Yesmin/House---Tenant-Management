import os
import queue
import subprocess
import threading
import tkinter as tk
from tkinter import ttk, messagebox
from pathlib import Path

APP_DIR = Path(__file__).resolve().parent
EXE_PATH = APP_DIR / ("visio_tech.exe" if os.name == "nt" else "visio_tech")

C = {
    "bg": "#F3F6FB", "navy": "#172957", "blue": "#2864D7", "text": "#243247",
    "muted": "#68778D", "white": "#FFFFFF", "green": "#198754", "red": "#B33A3A",
    "line": "#DCE4EF", "softblue": "#EAF1FF", "softgreen": "#E8F6ED", "softorange": "#FFF3E4"
}

class VisioTechApp:
    def __init__(self, root):
        self.root = root
        root.title("VISIO_TECH | House & Tenant Management")
        root.geometry("1280x850")
        root.minsize(950, 680)
        root.configure(bg=C["bg"])
        self.proc = None
        self.inbox = queue.Queue()
        self.pending = []
        self.active_action = None
        self.house_data = []
        self.filter_var = tk.StringVar(value="All Houses")
        self._style()
        self._build_shell()
        self._start_backend()
        root.after(80, self._poll)
        root.protocol("WM_DELETE_WINDOW", self._close)
        if self.proc:
            self._send("LIST")

    def _style(self):
        style = ttk.Style()
        try: style.theme_use("clam")
        except tk.TclError: pass
        style.configure("TCombobox", padding=7, font=("Segoe UI", 10))

    def _build_shell(self):
        header = tk.Frame(self.root, bg=C["navy"], padx=30, pady=20)
        header.pack(fill="x")
        tk.Label(header, text="VISIO_TECH", bg=C["navy"], fg="white", font=("Segoe UI", 25, "bold")).pack(anchor="w")
        tk.Label(header, text="House & Tenant Management System", bg=C["navy"], fg="#D7E2FA", font=("Segoe UI", 11)).pack(anchor="w", pady=(3,0))

        # Main page scrolls vertically so every action remains reachable on smaller screens.
        outer = tk.Frame(self.root, bg=C["bg"])
        outer.pack(fill="both", expand=True)
        self.canvas = tk.Canvas(outer, bg=C["bg"], highlightthickness=0)
        vbar = ttk.Scrollbar(outer, orient="vertical", command=self.canvas.yview)
        self.canvas.configure(yscrollcommand=vbar.set)
        vbar.pack(side="right", fill="y")
        self.canvas.pack(side="left", fill="both", expand=True)
        self.page = tk.Frame(self.canvas, bg=C["bg"], padx=24, pady=20)
        self.window_id = self.canvas.create_window((0,0), window=self.page, anchor="nw")
        self.page.bind("<Configure>", lambda e: self.canvas.configure(scrollregion=self.canvas.bbox("all")))
        self.canvas.bind("<Configure>", lambda e: self.canvas.itemconfigure(self.window_id, width=e.width))
        self.canvas.bind_all("<MouseWheel>", self._wheel)

        tk.Label(self.page, text="Management Dashboard", bg=C["bg"], fg=C["text"], font=("Segoe UI", 19, "bold")).pack(anchor="w", pady=(0,14))
        stats = tk.Frame(self.page, bg=C["bg"]); stats.pack(fill="x", pady=(0,18))
        self.stat_total = self._stat(stats,"TOTAL HOUSES","50",C["softblue"],"#1E4FA8")
        self.stat_vacant = self._stat(stats,"VACANT HOUSES","—",C["softgreen"],C["green"])
        self.stat_rented = self._stat(stats,"RENTED HOUSES","—",C["softorange"],"#A45B00")

        tk.Label(self.page, text="What would you like to do?", bg=C["bg"], fg=C["text"], font=("Segoe UI", 13, "bold")).pack(anchor="w", pady=(0,10))
        actions = tk.Frame(self.page, bg=C["bg"]); actions.pack(fill="x", pady=(0,18))
        self._action_card(actions, "＋", "Add tenant", "Register a tenant in a vacant house", "add", 0,0)
        self._action_card(actions, "−", "Remove tenant", "Vacate a rented house", "delete", 0,1)
        self._action_card(actions, "⌂", "Browse houses", "View all houses and tenant details", "browse", 0,2)
        self._action_card(actions, "⌕", "Search tenant", "Find a tenant using phone number", "search", 0,3)
        self._action_card(actions, "↗", "Find shortest route", "Find distance to a destination", "route", 1,0)
        self._action_card(actions, "☷", "Join waiting list", "Request a high-demand house", "wait_add", 1,1)
        self._action_card(actions, "≡", "Waiting list", "Review queued requests", "wait_list", 1,2)
        self._action_card(actions, "◷", "Operation history", "See recent system activity", "history", 1,3)

        self.action_panel = tk.Frame(self.page, bg=C["white"], padx=18, pady=16, highlightbackground=C["line"], highlightthickness=1)
        self.action_panel.pack(fill="x", pady=(0,16))
        self._show_empty_action()

        self.results_panel = tk.Frame(self.page, bg=C["white"], padx=18, pady=16, highlightbackground=C["line"], highlightthickness=1)
        self.results_panel.pack(fill="both", expand=True)
        self.results_title = tk.Label(self.results_panel, text="House overview", bg="white", fg=C["text"], font=("Segoe UI", 14, "bold"))
        self.results_title.pack(anchor="w")
        self.results_body = tk.Frame(self.results_panel, bg="white")
        self.results_body.pack(fill="both", expand=True, pady=(12,0))
        tk.Label(self.results_body, text="Choose an action above. Your forms and results will appear here.", bg="white", fg=C["muted"], font=("Segoe UI", 10)).pack(anchor="w")

        self.status = tk.Label(self.root, text="Connecting to VISIO_TECH backend…", bg="#E5EAF2", fg="#526176", anchor="w", padx=24, pady=8, font=("Segoe UI", 9))
        self.status.pack(fill="x")

    def _wheel(self, event):
        try: self.canvas.yview_scroll(int(-1*(event.delta/120)), "units")
        except Exception: pass

    def _stat(self, parent, title, value, bg, fg):
        card=tk.Frame(parent,bg=bg,padx=18,pady=12); card.pack(side="left",fill="x",expand=True,padx=(0,12))
        tk.Label(card,text=title,bg=bg,fg=fg,font=("Segoe UI",9,"bold")).pack(anchor="w")
        val=tk.Label(card,text=value,bg=bg,fg=fg,font=("Segoe UI",25,"bold")); val.pack(anchor="w",pady=(3,0))
        return val

    def _action_card(self,parent,icon,title,desc,key,row,col):
        card=tk.Frame(parent,bg="white",highlightbackground=C["line"],highlightthickness=1)
        card.grid(row=row,column=col,sticky="nsew",padx=5,pady=5)
        parent.grid_columnconfigure(col,weight=1,uniform="action")
        btn=tk.Button(card,text=f"{icon}   {title}\n\n{desc}",command=lambda k=key:self._select_action(k),
                      bg="white",fg=C["text"],activebackground=C["softblue"],activeforeground=C["text"],
                      relief="flat",bd=0,anchor="w",justify="left",padx=17,pady=18,
                      font=("Segoe UI",11,"bold"),wraplength=210,cursor="hand2")
        btn.pack(fill="both",expand=True)
        card.bind("<Button-1>",lambda e,k=key:self._select_action(k))

    def _clear_frame(self, frame):
        for w in frame.winfo_children(): w.destroy()

    def _show_empty_action(self):
        self._clear_frame(self.action_panel)
        tk.Label(self.action_panel,text="Select an action",bg="white",fg=C["text"],font=("Segoe UI",13,"bold")).pack(anchor="w")
        tk.Label(self.action_panel,text="Choose one of the large dashboard buttons to open its form here.",bg="white",fg=C["muted"],font=("Segoe UI",10)).pack(anchor="w",pady=(5,0))

    def _select_action(self,key):
        self.active_action=key
        self._clear_frame(self.action_panel)
        titles={"add":"Add a tenant","delete":"Remove a tenant","browse":"Browse houses","search":"Search tenant","route":"Find shortest route","wait_add":"Join waiting list","wait_list":"Waiting list","history":"Operation history"}
        tk.Label(self.action_panel,text=titles[key],bg="white",fg=C["text"],font=("Segoe UI",15,"bold")).pack(anchor="w",pady=(0,12))
        if key=="add": self._form_add()
        elif key=="delete": self._form_delete()
        elif key=="browse": self._render_houses()
        elif key=="search": self._form_search()
        elif key=="route": self._form_route()
        elif key=="wait_add": self._form_wait()
        elif key=="wait_list": self._send("WAIT_LIST"); self._set_results_title("Waiting list")
        elif key=="history": self._send("HISTORY"); self._set_results_title("Operation history")

    def _field(self,parent,label,default=""):
        box=tk.Frame(parent,bg="white"); box.pack(side="left",fill="x",expand=True,padx=(0,10),pady=4)
        tk.Label(box,text=label,bg="white",fg=C["muted"],font=("Segoe UI",9,"bold")).pack(anchor="w")
        ent=tk.Entry(box,font=("Segoe UI",10),relief="solid",bd=1)
        ent.pack(fill="x",ipady=7,pady=(4,0)); ent.insert(0,default)
        return ent

    def _button(self,parent,text,command):
        tk.Button(parent,text=text,command=command,bg=C["blue"],fg="white",activebackground="#1F50B5",relief="flat",padx=20,pady=9,font=("Segoe UI",10,"bold"),cursor="hand2").pack(side="left",padx=(0,8),pady=8)

    def _form_add(self):
        r=tk.Frame(self.action_panel,bg="white"); r.pack(fill="x")
        self.add_house=self._field(r,"Vacant house number (1–50)")
        r2=tk.Frame(self.action_panel,bg="white"); r2.pack(fill="x")
        self.add_name=self._field(r2,"Tenant name (use underscores instead of spaces)")
        self.add_age=self._field(r2,"Age")
        r3=tk.Frame(self.action_panel,bg="white"); r3.pack(fill="x")
        self.add_blood=self._field(r3,"Blood group","Unknown")
        self.add_religion=self._field(r3,"Religion","Not specified")
        self.add_nationality=self._field(r3,"Nationality","Bangladeshi")
        r4=tk.Frame(self.action_panel,bg="white"); r4.pack(fill="x")
        self.add_phone=self._field(r4,"Phone number")
        self._button(r4,"Add tenant",self._submit_add)
        tk.Label(self.action_panel,text="Names are stored as one word in the current C++ data model; use underscores for multi-word names.",bg="white",fg=C["muted"],font=("Segoe UI",8)).pack(anchor="w")

    def _submit_add(self):
        try: h=int(self.add_house.get()); age=int(self.add_age.get())
        except ValueError: messagebox.showwarning("Check details","House number and age must be numbers."); return
        vals=[self.add_name.get().strip(),self.add_blood.get().strip(),self.add_religion.get().strip(),self.add_nationality.get().strip(),self.add_phone.get().strip()]
        if not all(vals): messagebox.showwarning("Missing information","Please complete every field."); return
        self._send("\t".join(["ADD",str(h),vals[0],str(age),vals[1],vals[2],vals[3],"",vals[4]]))

    def _form_delete(self):
        row=tk.Frame(self.action_panel,bg="white"); row.pack(fill="x")
        self.del_house=self._field(row,"House number whose tenant should be removed")
        self._button(row,"Remove tenant",self._submit_delete)
        tk.Label(self.action_panel,text="The tenant record for the selected house will be cleared.",bg="white",fg=C["muted"],font=("Segoe UI",9)).pack(anchor="w")

    def _submit_delete(self):
        try: h=int(self.del_house.get())
        except ValueError: messagebox.showwarning("Check house","Enter a house number from 1 to 50."); return
        self._send(f"DELETE\t{h}")

    def _form_search(self):
        row=tk.Frame(self.action_panel,bg="white"); row.pack(fill="x")
        self.search_phone=self._field(row,"Tenant phone number")
        self._button(row,"Search",lambda:self._send("SEARCH\t"+self.search_phone.get().strip()))

    def _form_route(self):
        row=tk.Frame(self.action_panel,bg="white"); row.pack(fill="x")
        tk.Label(row,text="From house",bg="white",fg=C["muted"],font=("Segoe UI",9,"bold")).pack(side="left",padx=(0,7))
        self.route_house=ttk.Combobox(row,values=[f"H{i}" for i in range(1,51)],state="readonly",width=12); self.route_house.set("H5"); self.route_house.pack(side="left",padx=(0,20),ipady=4)
        tk.Label(row,text="Destination",bg="white",fg=C["muted"],font=("Segoe UI",9,"bold")).pack(side="left",padx=(0,7))
        dests=["PN","RCS","AGRANI","RC","RWC","RU","VU","ISLAMI_BANK_MEDICAL_COLLEGE","RAJSHAHI_MEDICAL_COLLEGE","ShB","NEW_MARKET","KHORKHORI"]
        self.route_dest=ttk.Combobox(row,values=dests,state="readonly",width=34); self.route_dest.set("RC"); self.route_dest.pack(side="left",padx=(0,12),ipady=4)
        self._button(row,"Find route",lambda:self._send(f"ROUTE\t{self.route_house.get()}\t{self.route_dest.get()}"))

    def _form_wait(self):
        row=tk.Frame(self.action_panel,bg="white"); row.pack(fill="x")
        self.wait_name=self._field(row,"Applicant name (use underscores for spaces)")
        self.wait_phone=self._field(row,"Phone number")
        row2=tk.Frame(self.action_panel,bg="white"); row2.pack(fill="x")
        tk.Label(row2,text="High-demand house",bg="white",fg=C["muted"],font=("Segoe UI",9,"bold")).pack(side="left",padx=(0,8))
        self.wait_house=ttk.Combobox(row2,values=["H5","H10","H15","H20","H25","H30","H45","H50"],state="readonly",width=12); self.wait_house.set("H5"); self.wait_house.pack(side="left",ipady=4)
        self._button(row2,"Join waiting list",lambda:self._send(f"WAIT_ADD\t{self.wait_name.get().strip()}\t{self.wait_phone.get().strip()}\t{self.wait_house.get()[1:]}"))

    def _set_results_title(self,title):
        self.results_title.config(text=title)
        self._clear_frame(self.results_body)

    def _render_houses(self):
        self._set_results_title("House directory")
        bar=tk.Frame(self.results_body,bg="white"); bar.pack(fill="x",pady=(0,12))
        tk.Label(bar,text="Filter",bg="white",fg=C["muted"],font=("Segoe UI",9,"bold")).pack(side="left",padx=(0,8))
        cb=ttk.Combobox(bar,textvariable=self.filter_var,values=["All Houses","Vacant Houses","Rented Houses"],state="readonly",width=18); cb.pack(side="left",ipady=4)
        cb.bind("<<ComboboxSelected>>",lambda e:self._draw_house_cards())
        self.house_grid=tk.Frame(self.results_body,bg="white"); self.house_grid.pack(fill="both",expand=True)
        self._draw_house_cards()
        self._send("LIST")

    def _draw_house_cards(self):
        if not hasattr(self,"house_grid"): return
        self._clear_frame(self.house_grid)
        filtered=[h for h in self.house_data if self.filter_var.get()=="All Houses" or (self.filter_var.get()=="Vacant Houses" and h[2]=="Vacant") or (self.filter_var.get()=="Rented Houses" and h[2]=="Rented")]
        for idx,h in enumerate(filtered):
            no,status,name,age,blood,religion,nationality,phone=h
            bg=C["softgreen"] if status=="Vacant" else C["softblue"]
            card=tk.Frame(self.house_grid,bg=bg,padx=12,pady=11,highlightbackground=C["line"],highlightthickness=1)
            card.grid(row=idx//4,column=idx%4,sticky="nsew",padx=5,pady=5)
            self.house_grid.grid_columnconfigure(idx%4,weight=1,uniform="house")
            tk.Label(card,text=f"HOUSE H{no}",bg=bg,fg=C["text"],font=("Segoe UI",10,"bold")).pack(anchor="w")
            tk.Label(card,text=status.upper(),bg=bg,fg=C["green"] if status=="Vacant" else "#1E4FA8",font=("Segoe UI",8,"bold")).pack(anchor="w",pady=(3,6))
            if status=="Rented":
                fields=[("Tenant",name.replace("_"," ")), ("Age",str(age)),("Blood",blood),("Phone",phone),("Religion",religion),("Nationality",nationality)]
                for k,v in fields:
                    tk.Label(card,text=f"{k}: {v}",bg=bg,fg=C["text"],font=("Segoe UI",8),anchor="w",wraplength=210,justify="left").pack(anchor="w")
            else:
                tk.Label(card,text="Available for rent",bg=bg,fg=C["muted"],font=("Segoe UI",8)).pack(anchor="w")
        if not filtered: tk.Label(self.house_grid,text="No houses match this filter.",bg="white",fg=C["muted"]).pack(anchor="w")

    def _start_backend(self):
        if not EXE_PATH.exists():
            messagebox.showerror("Executable not found",f"Cannot find {EXE_PATH}\nCompile main.cpp in MSYS2 UCRT64 first.")
            self.status.config(text="Backend executable missing."); return
        env=os.environ.copy()
        if os.name=="nt": env["PATH"]=os.pathsep.join([r"C:\msys64\ucrt64\bin",r"C:\msys64\usr\bin",env.get("PATH","")])
        try:
            self.proc=subprocess.Popen([str(EXE_PATH),"--gui"],cwd=APP_DIR,stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,encoding="utf-8",errors="replace",bufsize=1,env=env)
            threading.Thread(target=self._reader,daemon=True).start()
            self.status.config(text="Connected to the VISIO_TECH management backend.")
        except Exception as e: messagebox.showerror("Startup error",str(e))

    def _reader(self):
        try:
            for line in self.proc.stdout: self.inbox.put(line.rstrip("\r\n"))
        except Exception as e: self.inbox.put("ERROR\t"+str(e))

    def _send(self,command):
        if not self.proc or self.proc.poll() is not None:
            messagebox.showerror("Backend unavailable","The C++ backend is not running. Reopen the application."); return
        try:
            self.proc.stdin.write(command+"\n"); self.proc.stdin.flush()
            self.status.config(text="Request sent. Updating results…")
        except Exception as e: messagebox.showerror("Communication error",str(e))

    def _poll(self):
        try:
            while True:
                line=self.inbox.get_nowait()
                if line=="END":
                    self._handle_response(self.pending); self.pending=[]
                else: self.pending.append(line)
        except queue.Empty: pass
        if self.root.winfo_exists(): self.root.after(80,self._poll)

    def _handle_response(self,lines):
        houses=[]; counts=None; messages=[]; waits=[]; histories=[]; matches=[]; routes=[]
        for line in lines:
            p=line.split("\t")
            if p[0]=="HOUSE" and len(p)>=9:
                houses.append((int(p[1]),p[2],p[3],p[4],p[5],p[6],p[7],p[8]))
            elif p[0]=="COUNTS" and len(p)>=4: counts=(p[1],p[2],p[3])
            elif p[0] in ("OK","ERROR"): messages.append((p[0]," ".join(p[1:])))
            elif p[0]=="WAIT" and len(p)>=5: waits.append(p[1:])
            elif p[0]=="HIST" and len(p)>=3: histories.append((p[1]," ".join(p[2:])))
            elif p[0]=="MATCH": matches.append(p[1:])
            elif p[0]=="ROUTE": routes.append(" ".join(p[1:]))
        if houses:
            self.house_data=houses
            vacant=sum(1 for h in houses if h[1]=="Vacant"); rented=len(houses)-vacant
            self.stat_vacant.config(text=str(vacant)); self.stat_rented.config(text=str(rented)); self.stat_total.config(text=str(len(houses)))
            if self.active_action=="browse": self._draw_house_cards()
        if messages:
            self._set_results_title("Action result")
            for kind,msg in messages:
                fg=C["green"] if kind=="OK" else C["red"]
                tk.Label(self.results_body,text=msg,bg="white",fg=fg,font=("Segoe UI",11,"bold"),wraplength=900,justify="left").pack(anchor="w",pady=5)
            self._send("LIST")
        if matches:
            self._set_results_title("Tenant search result")
            for m in matches:
                labels=[("House", "H"+m[0]),("Name",m[1].replace("_"," ")), ("Age",m[2]),("Blood group",m[3]),("Religion",m[4]),("Nationality",m[5]),("Phone",m[6])]
                for k,v in labels: tk.Label(self.results_body,text=f"{k}: {v}",bg="white",fg=C["text"],font=("Segoe UI",10)).pack(anchor="w",pady=2)
        if routes:
            self._set_results_title("Shortest route")
            tk.Label(self.results_body,text=routes[0],bg="white",fg=C["text"],font=("Segoe UI",12,"bold"),wraplength=900,justify="left").pack(anchor="w")
        if waits or self.active_action=="wait_list":
            self._set_results_title("Waiting list")
            if not waits: tk.Label(self.results_body,text="The waiting list is empty.",bg="white",fg=C["muted"],font=("Segoe UI",10)).pack(anchor="w")
            else:
                self._table(self.results_body,["#","Applicant","House","Phone"],[[w[0],w[1],"H"+w[2],w[3]] for w in waits])
        if histories or self.active_action=="history":
            self._set_results_title("Operation history")
            if not histories: tk.Label(self.results_body,text="No operation history yet.",bg="white",fg=C["muted"]).pack(anchor="w")
            else: self._table(self.results_body,["#","Activity"],[[n,t] for n,t in histories])
        self.status.config(text="Ready — choose another dashboard action.")

    def _table(self,parent,headers,rows):
        table=tk.Frame(parent,bg="white"); table.pack(fill="x",anchor="nw")
        for c,h in enumerate(headers): tk.Label(table,text=h,bg="#EAF1FF",fg=C["text"],font=("Segoe UI",9,"bold"),padx=10,pady=8,anchor="w").grid(row=0,column=c,sticky="ew")
        for r,row in enumerate(rows,1):
            for c,val in enumerate(row): tk.Label(table,text=val,bg="white" if r%2 else "#F7F9FC",fg=C["text"],font=("Segoe UI",9),padx=10,pady=8,anchor="w",wraplength=500).grid(row=r,column=c,sticky="ew")
        for c in range(len(headers)): table.grid_columnconfigure(c,weight=1)

    def _close(self):
        try:
            if self.proc and self.proc.poll() is None:
                self.proc.stdin.write("QUIT\n"); self.proc.stdin.flush(); self.proc.terminate()
        except Exception: pass
        self.root.destroy()

if __name__=="__main__":
    root=tk.Tk(); app=VisioTechApp(root); root.mainloop()
