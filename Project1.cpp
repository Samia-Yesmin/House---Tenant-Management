#include<iostream>
#include<string>
using namespace std;
class Node;
Node* head=nullptr;
Node* tail=nullptr;
class Node{
public:
string number;
string name;
int age;
string blood_group;
string religion;
string nationality;
Node* next=nullptr;
void input()
{
    cout<<"Name, age, blood_group, religion, nationality, number"<<endl;
    cin>>name>>age>>blood_group>>religion>>nationality>>number;
}
};

void fixed_info()
{

    Node* node1 = new Node();
    node1->name= "Atkia_Fahamida";
    node1->age= 60;
    node1->nationality= "Bangladeshi";
    node1->religion= "Islam";
    node1->blood_group="B+";
    node1->number= "01718191253";

    Node* node2 = new Node();
    Node* node3 = new Node();

    Node* node4 = new Node();
    node4->name= "Samia_Yesmin";
    node4->age= 21;
    node4->nationality= "Bangladeshi";
    node4->religion= "Islam";
    node4->blood_group="B+";
    node4->number= "01711111809";

    Node* node5 = new Node();
    node5->name= "Fariha_Fairuz_Hossain";
    node5->age= 22;
    node5->nationality= "Bangladeshi";
    node5->religion= "Islam";
    node5->blood_group="AB+";
    node5->number= "01321909811";

    Node* node6 = new Node();
    Node* node7 = new Node();
    Node* node8 = new Node();

    Node* node9 = new Node();
    node9->name= "Nusrat_Jahan";
    node9->age= 19;
    node9->nationality= "Bangladeshi";
    node9->religion= "Islam";
    node9->blood_group="B-";
    node9->number= "01999237411";

    Node* node10 = new Node();
    Node* node11 = new Node();
    Node* node12 = new Node();

    Node* node13 = new Node();
    node13->name= "Srabonti_Paul";
    node13->age= 43;
    node13->nationality= "Bangladeshi";
    node13->religion= "Hindu";
    node13->blood_group="AB-";
    node13->number= "01929297401";

    Node* node14 = new Node();
    node14->name= "Larzida_Sumaiya";
    node14->age= 80;
    node14->nationality= "Bangladeshi";
    node14->religion= "Islam";
    node14->blood_group="AB-";
    node14->number= "01001327851";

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
    node19->number= "01926327410";

    Node* node20 = new Node();
    Node* node21 = new Node();
    Node* node22 = new Node();

    Node* node23 = new Node();
    node23->name= "Akash_Haldar";
    node23->age= 58;
    node23->nationality= "Bangladeshi";
    node23->religion= "Hindu";
    node23->blood_group="O-";
    node23->number= "01920987400";


    Node* node24 = new Node();
    Node* node25 = new Node();

    Node* node26 = new Node();
    node26->name= "Sumaiya_Yesmin";
    node26->age= 42;
    node26->nationality= "Bangladeshi";
    node26->religion= "Islam";
    node26->blood_group="A+";
    node26->number= "01082432100";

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
    node31->number= "01012345678";

    Node* node32 = new Node();
    node32->name= "Al_Tahmid";
    node32->age= 34;
    node32->nationality= "Bangladeshi";
    node32->religion= "Islam";
    node32->blood_group="AB+";
    node32->number= "01092735173";

    Node* node33 = new Node();

    Node* node34 = new Node();
    node34->name= "Sarowar_Hossain";
    node34->age= 63;
    node34->nationality= "Bangladeshi";
    node34->religion= "Islam";
    node34->blood_group="B+";
    node34->number= "01009871236";

    Node* node35 = new Node();
    node35->name= "Faria_Sultana";
    node35->age= 44;
    node35->nationality= "Bangladeshi";
    node35->religion= "Islam";
    node35->blood_group="A+";
    node35->number= "01321123244";

    Node* node36 = new Node();
    node36->name= "Fabiha_Eva";
    node36->age= 23;
    node36->nationality= "Bangladeshi";
    node36->religion= "Islam";
    node36->blood_group="AB+";
    node36->number= "01309156473";

    Node* node37 = new Node();
    Node* node38 = new Node();
    Node* node39 = new Node();

    Node* node40 = new Node();
    node40->name= "Najifa_Nishat";
    node40->age= 50;
    node40->nationality= "Bangladeshi";
    node40->religion= "Islam";
    node40->blood_group="AB+";
    node40->number= "01307685941";

    Node* node41 = new Node();
    node41->name= "Ruhul_Amin";
    node41->age= 60;
    node41->nationality= "Bangladeshi";
    node41->religion= "Islam";
    node41->blood_group="B+";
    node41->number= "01531989011";

    Node* node42 = new Node();
    node42->name= "Tanvir_Ahmed";
    node42->age= 52;
    node42->nationality= "Bangladeshi";
    node42->religion= "Islam";
    node42->blood_group="A+";
    node42->number= "01539273405";

    Node* node43 = new Node();

    Node* node44 = new Node();
    node44->name= "Jannatul_Mifta";
    node44->age= 29;
    node44->nationality= "Bangladeshi";
    node44->religion= "Islam";
    node44->blood_group="AB+";
    node44->number= "01539098765";

    Node* node45 = new Node();
    Node* node46 = new Node();

    Node* node47 = new Node();
    node47->name= "Barisha_Chowdhury";
    node47->age= 26;
    node47->nationality= "Bangladeshi";
    node47->religion= "Hindu";
    node47->blood_group="A+";
    node47->number= "01517236497";

    Node* node48 = new Node();
    Node* node49 = new Node();

    Node* node50 = new Node();
    node50->name= "Anu_Shetu";
    node50->age= 25;
    node50->nationality= "Bangladeshi";
    node50->religion= "Hindu";
    node50->blood_group="AB+";
    node50->number= "01512349876";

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
    tail= node50;
}
void insert_Tenant()
{
    Node* temp=head;

    while(temp!=nullptr)
    {
        if(temp->name=="")
        {
            temp->input();

            cout<<"Information inserted successfully!"<<endl;
            return;
        }
        temp=temp->next;
    }
    cout<<"No empty house available!"<<endl;
}

void delete_Tenant()
{
    string search_name;
    cout<<"Enter tenant name to delete: ";
    cin>>search_name;

    Node* temp = head;
    while(temp != nullptr)
    {
        if(temp->name==search_name)
        {
            temp->name= "";
            temp->age= 0;
            temp->blood_group= "";
            temp->religion= "";
            temp->nationality= "";
            temp->number= "";

            cout<<"Information deleted successfully!"<<endl;
            return;
        }

        temp = temp->next;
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
    cin>>choice;

    Node* temp=head;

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

int main()
{
    fixed_info();
    int choice;
    do
    {
        cout<<"\n===== HOUSE AND TENANT MANAGEMENT ====="<<endl;
        cout<<"1. Insert Tenant"<<endl;
        cout<<"2. Delete Tenant"<<endl;
        cout<<"3. Traverse Houses"<<endl;
        cout<<"4. Exit"<<endl;

        cout<<"Enter your choice: ";
        cin>>choice;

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
                cout<<"Program terminated!"<<endl;
                break;

            default:
                cout<<"Invalid choice!"<<endl;
        }

    }while(choice!=4);

    return 0;
}
