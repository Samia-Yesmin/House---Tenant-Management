#include<iostream>
#include<string>
#include<vector>
#include<map>
#include<utility>
#include<limits>
using namespace std;

class Node;
Node* head=nullptr;

string numberDiary[50]; //Array for Phone Number Diary

// Queue for selected high-demand houses
class WaitNode{
public:
    string name;
    string phone;
    int houseNo;
    WaitNode* next;

    WaitNode(string n, string p, int h)
    {
        name=n;
        phone=p;
        houseNo=h;
        next=nullptr;
    }
};

WaitNode* front=nullptr;
WaitNode* rear=nullptr;


// Stack for Operation History
class HistoryNode{
public:
    string action;
    HistoryNode* next;

    HistoryNode(string a){
        action=a;
        next=nullptr;
    }
};

HistoryNode* historyTop=nullptr;

void pushHistory(string action){
    HistoryNode* newnode=new HistoryNode(action);
    newnode->next=historyTop;
    historyTop=newnode;
}

void displayHistory(){
    if(historyTop==nullptr){
        cout<<"No operation history available!"<<endl;
        return;
    }

    cout<<"\n===== OPERATION HISTORY (STACK) ====="<<endl;
    HistoryNode* temp=historyTop;
    int count=1;

    while(temp!=nullptr){
        cout<<count<<". "<<temp->action<<endl;
        temp=temp->next;
        count++;
    }
}

// Safely read an integer without leaving cin in a failed state.
bool readInteger(int &value)
{
    if(cin >> value)
        return true;

    if(cin.eof())
        return false;

    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return false;
}

bool isValidPhone(string phone)
{
    if(phone.length()<7 || phone.length()>15)
        return false;

    for(int i=0; i<(int)phone.length(); i++)
    {
        if(phone[i]<'0' || phone[i]>'9')
            return false;
    }
    return true;
}

bool readTenantExtra(int &age, string &blood, string &religion, string &nationality)
{
    cout<<"Enter age, blood_group, religion, nationality: ";
    if(!readInteger(age))
    {
        cout<<"Invalid age! Tenant information was not saved."<<endl;
        return false;
    }

    if(age<=0 || !(cin>>blood>>religion>>nationality))
    {
        cout<<"Invalid tenant information! Please try again."<<endl;
        if(!cin.eof())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        return false;
    }
    return true;
}

void offerWaitingTenant(int houseNo);

class Node{
public:
    // CHANGED: Removed string number
    string name;
    int age=0;
    string blood_group;
    string religion;
    string nationality;
    Node* next=nullptr;

    bool input(string &phone)
    {
        string newName, newBlood, newReligion, newNationality, newPhone;
        int newAge;

        cout<<"Enter name, age, blood_group, religion, nationality: ";
        if(!(cin>>newName>>newAge>>newBlood>>newReligion>>newNationality))
        {
            cout<<"Invalid tenant information! Nothing was saved."<<endl;
            if(!cin.eof())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            return false;
        }

        cout<<"Enter Phone Number: ";
        if(!(cin>>newPhone) || newAge<=0 || !isValidPhone(newPhone))
        {
            cout<<"Invalid age or phone number! Nothing was saved."<<endl;
            if(!cin.eof())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            return false;
        }

        name=newName;
        age=newAge;
        blood_group=newBlood;
        religion=newReligion;
        nationality=newNationality;
        phone=newPhone;
        return true;
    }
};

void fixed_info()
{
    // CHANGED: Initialize all Array indexes as empty
    for(int i=0; i<50; i++)
    {
        numberDiary[i]="";
    }

    Node* node1 = new Node();
    node1->name= "Atkia_Fahamida";
    node1->age= 60;
    node1->nationality= "Bangladeshi";
    node1->religion= "Islam";
    node1->blood_group="B+";
    numberDiary[0]= "01718191253"; // CHANGED

    Node* node2 = new Node();
    Node* node3 = new Node();

    Node* node4 = new Node();
    node4->name= "Samia_Yesmin";
    node4->age= 21;
    node4->nationality= "Bangladeshi";
    node4->religion= "Islam";
    node4->blood_group="B+";
    numberDiary[3]= "01711111809"; // CHANGED

    Node* node5 = new Node();
    node5->name= "Fariha_Fairuz_Hossain";
    node5->age= 22;
    node5->nationality= "Bangladeshi";
    node5->religion= "Islam";
    node5->blood_group="AB+";
    numberDiary[4]= "01321909811"; // CHANGED

    Node* node6 = new Node();
    Node* node7 = new Node();
    Node* node8 = new Node();

    Node* node9 = new Node();
    node9->name= "Nusrat_Jahan";
    node9->age= 19;
    node9->nationality= "Bangladeshi";
    node9->religion= "Islam";
    node9->blood_group="B-";
    numberDiary[8]= "01999237411"; // CHANGED

    Node* node10 = new Node();
    Node* node11 = new Node();
    Node* node12 = new Node();

    Node* node13 = new Node();
    node13->name= "Srabonti_Paul";
    node13->age= 43;
    node13->nationality= "Bangladeshi";
    node13->religion= "Hindu";
    node13->blood_group="AB-";
    numberDiary[12]= "01929297401"; // CHANGED

    Node* node14 = new Node();
    node14->name= "Larzida_Sumaiya";
    node14->age= 80;
    node14->nationality= "Bangladeshi";
    node14->religion= "Islam";
    node14->blood_group="AB-";
    numberDiary[13]= "01001327851"; // CHANGED

    Node* node15 = new Node();
    Node* node16 = new Node();
    Node* node17 = new Node();
    Node* node18 = new Node();

    Node* node19 = new Node();
    node19->name= "Riya_Khatun";
    node19->age= 73;
    node19->nationality= "Bangladeshi";
    node19->religion= "Islam";
    node19->blood_group="O+";
    numberDiary[18]= "01926327410"; // CHANGED

    Node* node20 = new Node();
    Node* node21 = new Node();
    Node* node22 = new Node();

    Node* node23 = new Node();
    node23->name= "Akash_Haldar";
    node23->age= 58;
    node23->nationality= "Bangladeshi";
    node23->religion= "Hindu";
    node23->blood_group="O-";
    numberDiary[22]= "01920987400"; // CHANGED

    Node* node24 = new Node();
    Node* node25 = new Node();

    Node* node26 = new Node();
    node26->name= "Sumaiya_Yesmin";
    node26->age= 42;
    node26->nationality= "Bangladeshi";
    node26->religion= "Islam";
    node26->blood_group="A+";
    numberDiary[25]= "01082432100"; // CHANGED

    Node* node27 = new Node();
    Node* node28 = new Node();
    Node* node29 = new Node();
    Node* node30 = new Node();

    Node* node31 = new Node();
    node31->name= "Zerin_Akter";
    node31->age= 73;
    node31->nationality= "Bangladeshi";
    node31->religion= "Islam";
    node31->blood_group="A-";
    numberDiary[30]= "01012345678"; // CHANGED

    Node* node32 = new Node();
    node32->name= "Al_Tahmid";
    node32->age= 34;
    node32->nationality= "Bangladeshi";
    node32->religion= "Islam";
    node32->blood_group="AB+";
    numberDiary[31]= "01092735173"; // CHANGED

    Node* node33 = new Node();

    Node* node34 = new Node();
    node34->name= "Sarowar_Hossain";
    node34->age= 63;
    node34->nationality= "Bangladeshi";
    node34->religion= "Islam";
    node34->blood_group="B+";
    numberDiary[33]= "01009871236"; // CHANGED

    Node* node35 = new Node();
    node35->name= "Faria_Sultana";
    node35->age= 44;
    node35->nationality= "Bangladeshi";
    node35->religion= "Islam";
    node35->blood_group="A+";
    numberDiary[34]= "01321123244"; // CHANGED

    Node* node36 = new Node();
    node36->name= "Fabiha_Eva";
    node36->age= 23;
    node36->nationality= "Bangladeshi";
    node36->religion= "Islam";
    node36->blood_group="AB+";
    numberDiary[35]= "01309156473"; // CHANGED

    Node* node37 = new Node();
    Node* node38 = new Node();
    Node* node39 = new Node();

    Node* node40 = new Node();
    node40->name= "Najifa_Nishat";
    node40->age= 50;
    node40->nationality= "Bangladeshi";
    node40->religion= "Islam";
    node40->blood_group="AB+";
    numberDiary[39]= "01307685941"; // CHANGED

    Node* node41 = new Node();
    node41->name= "Ruhul_Amin";
    node41->age= 60;
    node41->nationality= "Bangladeshi";
    node41->religion= "Islam";
    node41->blood_group="B+";
    numberDiary[40]= "01531989011"; // CHANGED

    Node* node42 = new Node();
    node42->name= "Tanvir_Ahmed";
    node42->age= 52;
    node42->nationality= "Bangladeshi";
    node42->religion= "Islam";
    node42->blood_group="A+";
    numberDiary[41]= "01539273405"; // CHANGED

    Node* node43 = new Node();

    Node* node44 = new Node();
    node44->name= "Jannatul_Mifta";
    node44->age= 29;
    node44->nationality= "Bangladeshi";
    node44->religion= "Islam";
    node44->blood_group="AB+";
    numberDiary[43]= "01539098765"; // CHANGED

    Node* node45 = new Node();
    Node* node46 = new Node();

    Node* node47 = new Node();
    node47->name= "Barisha_Chowdhury";
    node47->age= 26;
    node47->nationality= "Bangladeshi";
    node47->religion= "Hindu";
    node47->blood_group="A+";
    numberDiary[46]= "01517236497"; // CHANGED

    Node* node48 = new Node();
    Node* node49 = new Node();

    Node* node50 = new Node();
    node50->name= "Anu_Shetu";
    node50->age= 25;
    node50->nationality= "Bangladeshi";
    node50->religion= "Hindu";
    node50->blood_group="AB+";
    numberDiary[49]= "01512349876"; // CHANGED

    head= node1;
    node1->next=node2;
    node2->next=node3;
    node3->next=node4;
    node4->next=node5;
    node5->next=node6;
    node6->next=node7;
    node7->next=node8;
    node8->next=node9;
    node9->next=node10;
    node10->next=node11;
    node11->next=node12;
    node12->next=node13;
    node13->next=node14;
    node14->next=node15;
    node15->next=node16;
    node16->next=node17;
    node17->next=node18;
    node18->next=node19;
    node19->next=node20;
    node20->next=node21;
    node21->next=node22;
    node22->next=node23;
    node23->next=node24;
    node24->next=node25;
    node25->next=node26;
    node26->next=node27;
    node27->next=node28;
    node28->next=node29;
    node29->next=node30;
    node30->next=node31;
    node31->next=node32;
    node32->next=node33;
    node33->next=node34;
    node34->next=node35;
    node35->next=node36;
    node36->next=node37;
    node37->next=node38;
    node38->next=node39;
    node39->next=node40;
    node40->next=node41;
    node41->next=node42;
    node42->next=node43;
    node43->next=node44;
    node44->next=node45;
    node45->next=node46;
    node46->next=node47;
    node47->next=node48;
    node48->next=node49;
    node49->next=node50;

}

void insert_Tenant()
{
    int choice;
    int i=0;
    int house;
    Node* temp=head;

    cout<<"\n1. Random House Allocation"<<endl;
    cout<<"2. Choose Your Own House"<<endl;
    cout<<"Enter your choice: ";
    if(!readInteger(choice))
    {
        cout<<"Invalid input! Please enter a number."<<endl;
        return;
    }

    if(choice==1)
    {
        while(temp!=nullptr)
        {
            if(temp->name=="")
            {
                cout<<"House "<<i+1<<" is allocated."<<endl;
                if(!temp->input(numberDiary[i]))
                    return;
                cout<<"Information inserted successfully!"<<endl;
                pushHistory("New tenant "+temp->name+" added to House H"+to_string(i+1));
                return;
            }

            temp=temp->next;
            i++;
        }

        cout<<"No vacant house available!"<<endl;
    }

    else if(choice==2)
    {
        cout<<"\nAvailable Houses: "<<endl;

        while(temp!=nullptr)
        {
            if(temp->name=="")
            {
                cout<<"House "<<i+1<<endl;
            }

            temp=temp->next;
            i++;
        }

        cout<<"\nEnter your chosen House Number: ";
        if(!readInteger(house))
        {
            cout<<"Invalid house number!"<<endl;
            return;
        }

        if(house<1 || house>50)
        {
            cout<<"Invalid House Number!"<<endl;
            return;
        }

        temp=head;
        i=0;

        while(temp!=nullptr)
        {
            if(i==house-1)
            {
                if(temp->name=="")
                {
                    if(!temp->input(numberDiary[i]))
                        return;

                    cout<<"House "<<house<<" allocated successfully!"<<endl;
                    pushHistory("New tenant "+temp->name+" added to House H"+to_string(house));
                    return;
                }
                else
                {
                    cout<<"This house is already rented!"<<endl;
                    return;
                }
            }

            temp=temp->next;
            i++;
        }
    }

    else
    {
        cout<<"Invalid choice!"<<endl;
    }
}

void delete_Tenant()
{
    string search_name;
    cout<<"Enter tenant name to delete: ";
    cin>>search_name;

    Node* temp = head;
    int i=0; // CHANGED: Track corresponding Array index

    while(temp != nullptr)
    {
        if(temp->name==search_name)
        {
            string deletedName=temp->name;
            temp->name= "";
            temp->age= 0;
            temp->blood_group= "";
            temp->religion= "";
            temp->nationality= "";

            numberDiary[i]=""; // CHANGED: Delete corresponding phone number

            cout<<"Information deleted successfully!"<<endl;
            pushHistory("Tenant "+deletedName+" deleted from House H"+to_string(i+1));
            offerWaitingTenant(i+1); // Check waiting list for this vacant house
            return;
        }

        temp = temp->next;
        i++; // CHANGED: Move to next Array index
    }

    cout<<"Tenant not found!"<<endl;
}

void traverse()
{
    int choice;
    int vacant=0, rented=0;
    int i=1;

    cout<<"\n===== TRAVERSE HOUSES ====="<<endl;
    cout<<"1. Vacant Houses"<<endl;
    cout<<"2. Rented Houses"<<endl;
    cout<<"3. All Houses"<<endl;
    cout<<"Enter your choice: ";
    if(!readInteger(choice))
    {
        cout<<"Invalid input! Please enter a number."<<endl;
        return;
    }

    Node* temp=head;
    if(choice==1)
        pushHistory("Viewed vacant houses");
    else if(choice==2)
        pushHistory("Viewed rented houses");
    else if(choice==3)
        pushHistory("Viewed all houses");

    if(choice==1)
    {
        cout<<"\nVacant Houses:"<<endl;

        while(temp!=nullptr)
        {
            if(temp->name=="")
            {
                cout<<"House "<<i<<endl;
                vacant++;
            }

            temp=temp->next;
            i++;
        }

        cout<<"Total Vacant Houses: "<<vacant<<endl;
    }

    else if(choice==2)
    {
        cout<<"\nRented Houses:"<<endl;

        while(temp!=nullptr)
        {
            if(temp->name!="")
            {
                cout<<"House "<<i<<endl;
                rented++;
            }

            temp=temp->next;
            i++;
        }

        cout<<"Total Rented Houses: "<<rented<<endl;
    }

    else if(choice==3)
    {
        cout<<"\nAll Houses:"<<endl;

        while(temp!=nullptr)
        {
            if(temp->name=="")
            {
                cout<<"House "<<i<<" : Vacant"<<endl;
                vacant++;
            }
            else
            {
                cout<<"House "<<i<<" : Rented"<<endl;
                rented++;
            }

            temp=temp->next;
            i++;
        }

        cout<<"\nTotal Vacant Houses: "<<vacant<<endl;
        cout<<"Total Rented Houses: "<<rented<<endl;
    }

    else
    {
        cout<<"Invalid choice!"<<endl;
    }
}
void search_Number()
{
    int house;

    cout<<"Enter House Number: ";
    if(!readInteger(house))
    {
        cout<<"Invalid House Number!"<<endl;
        return;
    }

    if(house<1 || house>50)
    {
        cout<<"Invalid House Number!"<<endl;
        return;
    }

    pushHistory("Searched phone number of House H"+to_string(house));
    if(numberDiary[house-1]=="")
    {
        cout<<"This house is vacant!"<<endl;
    }
    else
    {
        cout<<"Phone Number: "<<numberDiary[house-1]<<endl;
    }
}


// ================= QUEUE: WAITING LIST =================

// Selected high-demand houses for the waiting-list feature.
bool isHighDemandHouse(int houseNo)
{
    return houseNo==5 || houseNo==10 ||
           houseNo==15 || houseNo==20 ||
           houseNo==25 || houseNo==30 ||
           houseNo==45 || houseNo==50;
}

void enqueue(string name, string phone, int houseNo)
{
    WaitNode* newnode = new WaitNode(name, phone, houseNo);

    if(front==nullptr)
    {
        front=rear=newnode;
    }
    else
    {
        rear->next=newnode;
        rear=newnode;
    }
}

void displayWaitingList()
{
    pushHistory("Viewed waiting list");
    if(front==nullptr)
    {
        cout<<"Waiting List is empty!"<<endl;
        return;
    }

    WaitNode* temp=front;
    int count=1;

    cout<<"\n===== WAITING LIST (FIFO) ====="<<endl;
    while(temp!=nullptr)
    {
        cout<<count<<". Name: "<<temp->name
            <<" | House: H"<<temp->houseNo
            <<" | Phone: "<<temp->phone<<endl;
        temp=temp->next;
        count++;
    }
}

void joinWaitingList()
{
    string name, phone, houseInput;
    int houseNo=0;

    cout<<"\nHigh-Demand Houses: H5, H10, H15, H20, H25, H30, H45, H50"<<endl;
    cout<<"Enter your preferred house number (e.g. H5 or 5): ";
    cin>>houseInput;

    // Accept both H5 and 5 formats.
    if(houseInput.length()>0 && (houseInput[0]=='H' || houseInput[0]=='h'))
        houseInput=houseInput.substr(1);

    if(houseInput.empty())
    {
        cout<<"Invalid house number!"<<endl;
        return;
    }

    for(int i=0; i<(int)houseInput.length(); i++)
    {
        if(houseInput[i]<'0' || houseInput[i]>'9')
        {
            cout<<"Invalid house number! Enter like H5 or 5."<<endl;
            return;
        }
        houseNo=houseNo*10+(houseInput[i]-'0');
    }

    if(houseNo<1 || houseNo>50 || !isHighDemandHouse(houseNo))
    {
        cout<<"This house is not included in the high-demand waiting list."<<endl;
        return;
    }

    Node* house=head;
    for(int i=1; i<houseNo && house!=nullptr; i++)
        house=house->next;

    if(house==nullptr)
    {
        cout<<"House not found!"<<endl;
        return;
    }

    if(house->name=="")
    {
        cout<<"This house is currently vacant. Please use Insert Tenant option."<<endl;
        return;
    }

    cout<<"Enter your name: ";
    cin>>name;
    cout<<"Enter your phone number: ";
    cin>>phone;

    if(!isValidPhone(phone))
    {
        cout<<"Invalid phone number! Use 7 to 15 digits."<<endl;
        return;
    }

    WaitNode* check=front;
    while(check!=nullptr)
    {
        if(check->houseNo==houseNo && check->phone==phone)
        {
            cout<<"This phone number already has a request for House H"<<houseNo<<"."<<endl;
            return;
        }
        check=check->next;
    }

    enqueue(name, phone, houseNo);
    cout<<"You have been added to the waiting list for House H"<<houseNo<<"."<<endl;
    pushHistory(name+" joined waiting list for House H"+to_string(houseNo));
}

// When a house becomes vacant, the earliest request for that house is offered first.
void offerWaitingTenant(int houseNo)
{
    while(true)
    {
        WaitNode* temp=front;
        WaitNode* previous=nullptr;

        // Find the first request for this particular house.
        while(temp!=nullptr && temp->houseNo!=houseNo)
        {
            previous=temp;
            temp=temp->next;
        }

        if(temp==nullptr)
        {
            cout<<"No waiting request for House H"<<houseNo<<"."<<endl;
            return;
        }

        cout<<"\nWaiting applicant found: "<<temp->name<<endl;
        cout<<"House H"<<houseNo<<" is now vacant."<<endl;
        cout<<"1. Accept house"<<endl;
        cout<<"2. Decline house"<<endl;
        cout<<"Enter choice: ";

        int choice;
        if(!readInteger(choice))
        {
            cout<<"Invalid input! Request remains in the waiting list."<<endl;
            return;
        }

        if(choice!=1 && choice!=2)
        {
            cout<<"Invalid choice! Request remains in the waiting list."<<endl;
            return;
        }

        // Remove this request while preserving the order of the remaining queue.
        if(previous==nullptr)
            front=temp->next;
        else
            previous->next=temp->next;

        if(temp==rear)
            rear=previous;

        string applicantName=temp->name;
        string applicantPhone=temp->phone;
        delete temp;

        if(front==nullptr)
            rear=nullptr;

        if(choice==1)
        {
            Node* house=head;
            for(int i=1; i<houseNo && house!=nullptr; i++)
                house=house->next;

            if(house==nullptr)
            {
                cout<<"House not found!"<<endl;
                return;
            }

            int age;
            string blood, religion, nationality;
            if(!readTenantExtra(age, blood, religion, nationality))
            {
                // Restore the request at the front so it is not lost.
                WaitNode* restored=new WaitNode(applicantName, applicantPhone, houseNo);
                restored->next=front;
                front=restored;
                if(rear==nullptr)
                    rear=restored;
                return;
            }

            house->name=applicantName;
            house->age=age;
            house->blood_group=blood;
            house->religion=religion;
            house->nationality=nationality;
            numberDiary[houseNo-1]=applicantPhone;

            cout<<"House H"<<houseNo<<" allocated to "<<applicantName<<" successfully!"<<endl;
            pushHistory(applicantName+" got House H"+to_string(houseNo)+" from waiting list");
            return;
        }
        else
        {
            cout<<"Request declined and removed from waiting list."<<endl;
            pushHistory(applicantName+" declined House H"+to_string(houseNo));
            // Check the next request for this same house.
        }
    }
}

// ================= END OF QUEUE MODULE =================


// ================= GRAPH: ROUTE FINDER =================


const int INF = 1000000000;

vector<string> nodeName;
map<string, int> nodeID;
vector<vector<pair<int, int> > > graph;

int addNode(string name)
{
    int id = (int)nodeName.size();
    nodeName.push_back(name);
    nodeID[name] = id;
    graph.push_back(vector<pair<int, int> >());
    return id;
}

void addEdge(string a, string b, int distance)
{
    int u = nodeID[a];
    int v = nodeID[b];

    graph[u].push_back(make_pair(v, distance));
    graph[v].push_back(make_pair(u, distance));
}

void fixed_graph()
{
    // 8 road junctions
    for(int i = 1; i <= 8; i++)
        addNode("J" + to_string(i));

    // 50 houses: same house IDs as the Linked List
    for(int i = 1; i <= 50; i++)
        addNode("H" + to_string(i));

    // Schools
    addNode("PN");
    addNode("RCS");
    addNode("AGRANI");

    // Colleges
    addNode("RC");
    addNode("RWC");

    // Universities
    addNode("RU");
    addNode("VU");

    // Hospitals
    addNode("ISLAMI_BANK_MEDICAL_COLLEGE");
    addNode("RAJSHAHI_MEDICAL_COLLEGE");

    // Markets
    addNode("ShB");
    addNode("NEW_MARKET");
    addNode("KHORKHORI");

    // Roads between junctions
    addEdge("J1", "J2", 400);
    addEdge("J2", "J3", 550);
    addEdge("J3", "J4", 350);
    addEdge("J4", "J5", 600);
    addEdge("J5", "J6", 450);
    addEdge("J6", "J7", 500);
    addEdge("J7", "J8", 750);

    // Additional connecting roads
    addEdge("J1", "J4", 900);
    addEdge("J2", "J5", 800);
    addEdge("J3", "J6", 700);
    addEdge("J4", "J7", 850);
    addEdge("J5", "J8", 950);
    addEdge("J2", "J7", 1200);

    // Connect every house to two nearby junctions
    for(int i = 1; i <= 50; i++)
    {
        string house = "H" + to_string(i);

        int block = (i - 1) / 10;
        int junction = block + 1;

        if(junction > 7)
            junction = 7;

        string j1 = "J" + to_string(junction);
        string j2 = "J" + to_string(junction + 1);

        int distance1 = 100 + (i % 5) * 30;
        int distance2 = 180 + (i % 4) * 40;

        addEdge(house, j1, distance1);
        addEdge(house, j2, distance2);
    }

    // Facilities
    addEdge("PN", "J1", 250);
    addEdge("RCS", "J5", 300);
    addEdge("AGRANI", "J8", 350);

    addEdge("RC", "J3", 400);
    addEdge("RWC", "J7", 300);

    addEdge("RU", "J2", 500);
    addEdge("VU", "J6", 450);

    addEdge("ISLAMI_BANK_MEDICAL_COLLEGE", "J3", 200);
    addEdge("RAJSHAHI_MEDICAL_COLLEGE", "J1", 350);

    addEdge("ShB", "J2", 200);
    addEdge("NEW_MARKET", "J5", 250);
    addEdge("KHORKHORI", "J7", 220);
}

bool isHouse(string name)
{
    if(name.length() < 2 || name[0] != 'H')
        return false;

    for(int i = 1; i < (int)name.length(); i++)
    {
        if(name[i] < '0' || name[i] > '9')
            return false;
    }

    int number = stoi(name.substr(1));

    return number >= 1 && number <= 50 && name == "H" + to_string(number);
}

bool isFacility(string name)
{
    return name == "PN" || name == "RCS" || name == "AGRANI" ||
           name == "RC" || name == "RWC" ||
           name == "RU" || name == "VU" ||
           name == "ISLAMI_BANK_MEDICAL_COLLEGE" || name == "RAJSHAHI_MEDICAL_COLLEGE" ||
           name == "ShB" || name == "NEW_MARKET" || name == "KHORKHORI";
}

void dijkstra(string source, string destination)
{
    int start = nodeID[source];
    int finish = nodeID[destination];

    int n = (int)nodeName.size();

    vector<int> dist(n, INF);
    vector<int> parent(n, -1);
    vector<bool> visited(n, false);

    dist[start] = 0;

    for(int i = 0; i < n; i++)
    {
        int u = -1;

        // Find the nearest unvisited node
        for(int j = 0; j < n; j++)
        {
            // Other houses are not used as intermediate road points.
            // The selected source house can still connect to the road network.
            bool isOtherHouse = (isHouse(nodeName[j]) && j != start);

            if(!visited[j] && !isOtherHouse &&
               (u == -1 || dist[j] < dist[u]))
                u = j;
        }

        if(u == -1 || dist[u] == INF)
            break;

        visited[u] = true;

        if(u == finish)
            break;

        // Update the distances of adjacent nodes
        for(int j = 0; j < (int)graph[u].size(); j++)
        {
            int v = graph[u][j].first;
            int weight = graph[u][j].second;

            if(!visited[v] && dist[u] + weight < dist[v])
            {
                dist[v] = dist[u] + weight;
                parent[v] = u;
            }
        }
    }

    if(dist[finish] == INF)
    {
        cout << "No route found!" << endl;
        return;
    }

    // Reconstruct the shortest path
    vector<int> path;
    int current = finish;

    while(current != -1)
    {
        path.push_back(current);
        current = parent[current];
    }

    // Reverse the path
    for(int i = 0, j = (int)path.size() - 1; i < j; i++, j--)
    {
        int temp = path[i];
        path[i] = path[j];
        path[j] = temp;
    }

    cout << "\nShortest distance: " << dist[finish] << " meters" << endl;
    cout << "Route: ";

    for(int i = 0; i < (int)path.size(); i++)
    {
        cout << nodeName[path[i]];

        if(i != (int)path.size() - 1)
            cout << " -> ";
    }

    cout << endl;
}

void route_Finder()
{
    string source, destination;

    cout << "\n===== VISIO_TECH ROUTE FINDER =====" << endl;
    cout << "Enter your house (H1-H50): ";
    cin >> source;

    if(!isHouse(source))
    {
        cout << "Invalid house number!" << endl;
        return;
    }

    cout << "\nAvailable Destinations:" << endl;
    cout << "Schools: PN, RCS, AGRANI" << endl;
    cout << "Colleges: RC, RWC" << endl;
    cout << "Universities: RU, VU" << endl;
    cout << "Hospitals: ISLAMI_BANK_MEDICAL_COLLEGE, RAJSHAHI_MEDICAL_COLLEGE" << endl;
    cout << "Markets: ShB, NEW_MARKET, KHORKHORI" << endl;

    cout << "\nEnter destination: ";
    cin >> destination;

    if(!isFacility(destination))
    {
        cout << "Invalid destination!" << endl;
        return;
    }

    pushHistory("Searched shortest route from "+source+" to "+destination);
    dijkstra(source, destination);
}

// ================= END OF GRAPH MODULE =================

void clearMemory()
{
    while(head!=nullptr)
    {
        Node* temp=head;
        head=head->next;
        delete temp;
    }

    while(front!=nullptr)
    {
        WaitNode* temp=front;
        front=front->next;
        delete temp;
    }
    rear=nullptr;

    while(historyTop!=nullptr)
    {
        HistoryNode* temp=historyTop;
        historyTop=historyTop->next;
        delete temp;
    }
}

int main()
{
    fixed_info();
    fixed_graph();

    int choice;

    while(true)
    {
        cout << "\n===== HOUSE AND TENANT MANAGEMENT =====" << endl;
        cout << "1. Insert Tenant" << endl;
        cout << "2. Delete Tenant" << endl;
        cout << "3. Traverse Houses" << endl;
        cout << "4. Search Phone Number" << endl;
        cout << "5. Find Shortest Route" << endl;
        cout << "6. Join Waiting List" << endl;
        cout << "7. View Waiting List" << endl;
        cout << "8. View Operation History" << endl;
        cout << "9. Exit" << endl;

        cout << "Enter your choice: ";
        if(!readInteger(choice))
        {
            cout << "Invalid input! Please enter a number." << endl;
            if(cin.eof())
                break;
            continue;
        }

        switch(choice)
        {
            case 1:
                insert_Tenant();
                break;

            case 2:
                delete_Tenant();
                break;

            case 3:
                traverse();
                break;

            case 4:
                search_Number();
                break;

            case 5:
                route_Finder();
                break;

            case 6:
                joinWaitingList();
                break;

            case 7:
                displayWaitingList();
                break;

            case 8:
                displayHistory();
                break;

            case 9:
                cout << "Program terminated!" << endl;
                break;

            default:
                cout << "Invalid choice!" << endl;
        }

        if(choice == 9)
            break;
    }

    clearMemory();
    return 0;
}
