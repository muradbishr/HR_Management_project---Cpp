#include <bits/stdc++.h>
using namespace std;

struct _Employee_Data
{

    string _First_Name, _Last_Name ;

    int _SNN ,_Hours,type;

    double _Wage, _Salary,_Gross_Salary, _Commission_Rate;

    bool _Exist=true,_Entering=false;
};
//******************************( Global varible )******************************
vector<_Employee_Data> All_Employee;
size_t choice;
_Employee_Data Info_of_Employee,_empty;
//******************************( Function prototype part )**********************
void _start();
void _Employee_Menue();
void _Employee_Menue2(int);
void _All_Employee(int);
void _Add_Employee(int);
void _Edit_employee_info(int);
void _Delate_Employee(int);
int _Test(int);
int show(int,int);
void _Search_Employee();
void Employee_search(int);
void _Top_Employee_Salaey();
void _Add_data_to_file();
void _move_from_file();
void _type_Of_Employee(int type);
//------------( main function )---------------
int main()
{
    //Employee_search(1,0);
    _start();
    return 0;

}
//----------------------------------------------
void _start()
{
    cout<<"\n(1) Employee"
        <<"\n(2) Search"
        <<"\n(3) View top 5 salary"
        <<"\n(4) Exit program\n";
    cin>>choice;
    system("cls");
    switch(choice)
    {
    case 1:
        cout<<"****** Employee ******\n";
        _Employee_Menue();
        break;
    case 2:
         _Search_Employee();
        break;
    case 3:
        _Top_Employee_Salaey();
        break;
    case 4:
        cout<<"Thank you !"<<endl;
        break;
    default:
        main();
        break;
    }
}
void _Employee_Menue()
{
    int choice;
    system("cls");
    cout<<"(1) Salaried Employee:\n"
        <<"(2) Hourly Employee:\n"
        <<"(3) Commission Employee:\n"  //	(100000)*(50/10)/10<<endl;
        <<"(4) Back:\n";               // part one is the price of items an 50 is commissonrate
    cin>>choice;
    system("cls");
    switch(choice)
    {
    case 1:
        cout<<"****** Salaried Employee ******\n";
        _Employee_Menue2(choice-1);
        break;
    case 2:
        cout<<"****** Hourly Employee ******\n";
        _Employee_Menue2(choice-1);
        break;
    case 3:
        cout<<"****** Commission Employee ******\n";
        _Employee_Menue2(choice-1);
        break;
    case 4:
        main();
        break;
    default:
        cout<<"Error,Enter in the range of (1-4)\n";
        _Employee_Menue();
    }
}
//----------------------------------------------
void _Employee_Menue2(int Indx)
{
    cout<<"1) Show all Employee\n"
        <<"2) Add new Employee\n"
        <<"3) Delate Employee\n"
        <<"4) Edit Employee information\n"
        <<"5) Back\n"
        <<"6) Back to Main Menue\n";
    cin>>choice;
    system("cls");
    switch(choice)
    {
    case 1:
        _All_Employee(Indx);
        break;
    case 2:
        _Add_Employee(Indx);
        break;
    case 3:
        _Delate_Employee(Indx);
        break;
    case 4:
         _Edit_employee_info(Indx);
        break;
    case 5:
        _Employee_Menue();
        break;
    case 6:
        _start();
        break;
    default:
        cout<<"Error\n";
    }
}
//----------------------------------------------
void _Add_Employee(int Indx)
{
    int again=0;
   // All_Employee.clear();
    do
    {
        Info_of_Employee.type=Indx;
        cin.ignore();
        cout<<"Enter the first name::\n";
        getline(cin,Info_of_Employee._First_Name);


        cout<<"Enter the last name::\n";
        getline(cin, Info_of_Employee._Last_Name);

        cout<<"Enter the SSN::\n";
        cin>>Info_of_Employee._SNN;
        if(Indx==0)
        {
            do
            {
                cout<<"Enter the Salary::\n";
                cin>>Info_of_Employee._Salary;
            }
            while(Info_of_Employee._Salary<0);
        }
        else if(Indx==1)
        {
            do
            {
                cout<<"Enter the Wage::\n";
                cin>>Info_of_Employee._Wage;
            }
            while(Info_of_Employee._Wage<0);
            do
            {
                cout<<"Enter the hours::\n";
                cin>>Info_of_Employee._Hours;
            }
            while(Info_of_Employee._Hours<1||Info_of_Employee._Hours>50);

            Info_of_Employee._Salary=Info_of_Employee._Hours*Info_of_Employee._Wage;
        }
        else if(Indx==2)
        {
            do
            {
                cout<<"Enter the Gross Salary::\n";
                cin>>Info_of_Employee._Gross_Salary;
            }
            while(Info_of_Employee._Salary<0);
            do
            {

                cout<<"Enter the commisssion rate(Decimal)::\n";
                cin>>Info_of_Employee._Commission_Rate;
            }
            while(Info_of_Employee._Commission_Rate>1||Info_of_Employee._Commission_Rate<0);
            Info_of_Employee._Salary=Info_of_Employee._Gross_Salary*Info_of_Employee._Commission_Rate;
        }

        Info_of_Employee._Entering=true;
        All_Employee.push_back(Info_of_Employee);

        cout<<"Press (1) to regestr again,or (0) to back:\n";
        cin>>again;
    }
    while(again==1);

    _Add_data_to_file();


    _Employee_Menue2(Indx);
}
//----------------------------------------------
void _type_Of_Employee(int type)
{

    if(type==0)
    {
        cout<<"\n\t---Salaried Employee---"<<"\n";
    }
    else if(type==1)
    {
        cout<<"\n\t---Hourly Employee---"<<"\n";
    }
    else if(type==2)
    {
        cout<<"\n\t---tCommission Employee---"<<endl;

    }
    cout<<"\t--------------------------\n";
}
void _All_Employee(int Indx)
{

    _move_from_file();
    int counter=1;
    bool f=false;
    _type_Of_Employee(Indx);
    cout<<"-  F-Name   |L-Name   |SSN   |Salary \n";
    cout<<"------------------------------------------\n";
    for(auto Employee:All_Employee)
    {
//This condition specify the number of Employee we have regested
        if(Employee.type==Indx&&Employee._Entering==true)
        {
//This condition specify the Employees that are not delated
            if(Employee._Exist==true)
            {
                cout<<counter<<") "<<setw(10)<<left<<Employee._First_Name<<setw(10)<<left<<Employee._Last_Name<<setw(7)<<left
                    <<Employee._SNN<<setw(7)<<left<<Employee._Salary<<"\n";
                counter++;
            }
//This else statement for delated Employees
            else if(Employee._Exist==false)
            {
                cout<<counter<<") Delated.\n";
                counter++;
            }
            f=true;
        }
    }
// this is if we have not regested any employee yet
    if(f==false)
        cout<<"No Employee found !\n";
    cin.get();
    getchar();
    All_Employee.clear();
    _Employee_Menue2(Indx);
}
void _Delate_Employee(int Indx)
{
    _move_from_file();
    int temp,choice;
    temp= _Test(Indx);
    if(temp==-1)
    {
        cout<<"Employee not found\n";
        temp= _Test(Indx);
    }
    else if(temp==-2)
    {
        cout<<"This Employee is Delated.\n";
    }
    //Edit The information of Salary employees
    else
    {

        cout<<All_Employee[temp]._First_Name<<" "<<All_Employee[temp]._Last_Name<<"\n";
        cout<<"This Employee will bwe delated\n";
        All_Employee[temp]._Exist=false;
        All_Employee[temp]._Salary=0;

         ofstream Employee_File;
         Employee_File.open("EmployeeInfo.txt");
         remove("EmployeeInfo.txt");
        _Add_data_to_file();
    }
     _Employee_Menue2(Indx);
}
int _Test(int Index)
{
    int number,tempnum=-1;
    cout<<"Enter The SSN of employee::\n";
    cin>>number;
    for(size_t i{NULL}; i<All_Employee.size(); i++)
    {
        if(number==All_Employee[i]._SNN)
        {
            if(All_Employee[i]._Exist==false)
                return-2;
            else
                return i;
        }
    }
    return tempnum;
}

void _Edit_employee_info(int Index)
{


    _move_from_file();
    int temp,choice,again;
    do
    {
        temp= _Test(Index);
        if(temp==-1)
        {
            cout<<"Employee not found\n";
            temp= _Test(Index);
        }
        else if(temp==-2)
        {
            cout<<"This Employee is Delated.\n";
        }
        //Edit The information of Salary employees
        else
        {
            choice= show(Index,temp);
            system("cls");

            switch(choice)
            {
            case 1://Edit the first name for any employee
                cout<<"Edit The first name::\n";
                cin.ignore();
                getline(cin,All_Employee[temp]._First_Name);
                break;
            case 2://Edit the last name for any employee
                cout<<"Edit The last name::\n";
                cin.ignore();
                getline(cin,All_Employee[temp]._Last_Name);
                break;
            case 3://Edit the SSN name for any employee
                cout<<"Edit The SSN::\n";
                cin>>All_Employee[temp]._SNN;
                break;

                case 4://Edit the salary name for Salary employee
                    cout<<"Edit The Salary::\n";
                    cin>>All_Employee[temp]._Salary;
                    break;


            case 5://Edit the wage name for hourly employee
                cout<<"Edit The Wage::\n";
                cin>>All_Employee[temp]._Wage;
                break;
            case 6://Edit the hours name for hourly employee
                cout<<"Edit The Hours::\n";
                cin>>All_Employee[temp]._Hours;
                break;

                All_Employee[temp]._Salary=
                    All_Employee[temp]._Hours*All_Employee[temp]._Wage;


            case 7://Edit the Gross salary name for commission employee
                cout<<"Edit The gross salary::\n";
                cin>>All_Employee[temp]._Gross_Salary;
                break;
            case 8://Edit the commission rate name for commission employee
                cout<<"Edit The Commission rate(Decimal)::\n";
                cin>>All_Employee[temp]._Commission_Rate;
                break;

                All_Employee[temp]._Salary=
                    All_Employee[temp]._Gross_Salary*All_Employee[temp]._Commission_Rate;
            }
            }
            cout<<"press 1 to edit another person or 0 to go back\n";
            cin>>again;


    }while(again==1);


      ofstream Employee_File;
      Employee_File.open("EmployeeInfo.txt");
      remove("EmployeeInfo.txt");
     _Add_data_to_file();
     _Employee_Menue2(Index);
}
int show(int x,int y)
{
    int temp_choice;
    _type_Of_Employee(x);
    cout<<"(1) First Name: "<<All_Employee[y]._First_Name<<"\n"
        <<"(2) Last Name : "<<All_Employee[y]._Last_Name<<"\n"
        <<"(3) The SSN   : "<<All_Employee[y]._SNN<<"\n";

        if(x==0)
    {
        cout<<"(4) The Salary: $"<<All_Employee[y]._Salary<<"\n";
    }

    else if(x==1)
    {
        cout<<"(4) The Wage  : "<<All_Employee[y]._Wage<<"\n"
            <<"(5) The Hours : "<<All_Employee[y]._Hours<<"\n";

    }
    else if(x==2)
    {
                cout<<"(4) Gross Sales :"<<All_Employee[y]._Gross_Salary<<"\n"
                <<"(5) Commission Rat :"<<All_Employee[y]._Commission_Rate<<"\n";


    }
    cout<<"--------------------------\n";
    cout<<"Which one do you want to edit::\n";
    cin>>temp_choice;
    if(x==1&&temp_choice>3)
        temp_choice+=1;
    else if(x==2&&temp_choice>3)
        temp_choice+=3;
    return temp_choice;
}
void _Search_Employee()
{
    _move_from_file();
    int choice,temp_ssn;
    char again;
    string temp_name;
    do
    {
        cout<<"(1) Search by First name\n"
            <<"(2) Search by Last name\n"
            <<"(3) Search by SSN\n";
        cin>>choice;
        system("cls");
        switch(choice)
        {
//Searching an Employee from any type by the first name
        case 1:
            cout<<"Enter the first name::\n";
            cin.ignore();
            getline(cin,temp_name);
            for(size_t i{NULL}; i<All_Employee.size(); i++)
            {
                if(temp_name==All_Employee[i]._First_Name)
                {
                     if(All_Employee[i]._Exist==false)
                     cout<<"This Employee is Delated.\n";
                     else
                    Employee_search(i);
                    break;
                }

                else
                {
                    if(i==All_Employee.size()-1)
                    {
                        system("cls");
                    cout<<"\n!!!Employee first name not found,try another way!!!\n\n";
                    break;
                    }
                }//Erroe message if there is no Employee found
            }
            break;

//Searching an Employee from any type by the last name
        case 2:
            cout<<"Enter the Last name::\n";
            cin.ignore();
            getline(cin,temp_name);
            for(size_t i={NULL}; i<All_Employee.size(); i++)
            {
                if(temp_name==All_Employee[i]._Last_Name)
                {
                    if(All_Employee[i]._Exist==false)
                     cout<<"This Employee is Delated.\n";
                     else
                    Employee_search(i);
                    break;
                }
                else
                {
                    if(i==All_Employee.size()-1)
                    {
                        system("cls");
                    cout<<"\n!!!Employee Last name not found,try another way!!!\n\n";
                    break;
                    }
                }//Erroe message if there is no Employee found
            }
            break;

//Searching an Employee from any type by the SSN
        case 3:
            cout<<"Enter the SSN::\n";
            cin>>temp_ssn;
            for(size_t i{NULL}; i<All_Employee.size(); i++)
            {
                if(temp_ssn==All_Employee[i]._SNN)
                {
                     if(All_Employee[i]._Exist==false)
                     cout<<"This Employee is Delated.\n";
                     else
                    Employee_search(i);
                    break;
                }
                else
                {
                    if(i==All_Employee.size()-1)
                    {
                      system("cls");
                    cout<<"\n!!!Employee SSN name not found,try another way!!!\n\n";
                    break;
                    }
                }//Erroe message if there is no Employee found
            }
            break;

        default:
            cout<<"out of range ,Enter again\n";
            _Search_Employee();
        }//switch end
        cout<<"Do you want to search again (y/Y OR n/N)?\n";
        cin>>again;
    }
    while(again=='y'||again=='Y');
    All_Employee.clear();
    main();
}
//----------------------------------------------
void Employee_search(int n)
{
        _type_Of_Employee(All_Employee[n].type);
           cout <<"(1) First Name: "<<All_Employee[n]._First_Name<<"\n"
            <<"(2) Last Name : "<<All_Employee[n]._Last_Name<<"\n"
            <<"(3) The SSN   : "<<All_Employee[n]._SNN<<"\n";

    if(All_Employee[n].type==1)
    {
            cout<<"(4) The Wage  : "<<All_Employee[n]._Wage<<"\n"
            <<"(5) The Hours : "<<All_Employee[n]._Hours<<"\n"
            <<"(6) Hourlay Employee Salary:$"<<All_Employee[n]._Salary<<"\n"
            <<"--------------------------\n";
    }
   else  if(All_Employee[n].type==2)
    {


            cout<<"(4) Gross Sales :"<<All_Employee[n]._Gross_Salary<<"\n"
            <<"(5) Commission Rat :"<<All_Employee[n]._Commission_Rate<<"\n"
            <<"(6) Commission Employee Salary:$"<<All_Employee[n]._Salary<<"\n"
            <<"--------------------------\n";
    }else
    {
         cout<<"(4) The Salary: $"<<All_Employee[n]._Salary<<"\n"
         <<"--------------------------\n";
    }
//The end of function
}
//This function for showing 5 top salary for each type of Employee.
void _Top_Employee_Salaey()
{
    _move_from_file();

  _Employee_Data temp;
    for(size_t i{NULL}; i<All_Employee.size(); i++)
    {
        for(size_t x{NULL}; x<All_Employee.size(); x++)
        {
            if(All_Employee[x]._Salary < All_Employee[i]._Salary)
            {
               temp=All_Employee[i];
               All_Employee[i]=All_Employee[x];
               All_Employee[x]=temp;
            }
        }
    }

    system("cls");
    cout<<"######## The top 5 Employee salary #########\n";
    cout<<"*********** Salary Employees ************\n";
//display five top salary Employee's salary
     int _count=0;
    for(size_t i{NULL}; i<All_Employee.size(); i++)
    {
        if(All_Employee[i].type==0){
        if(All_Employee[i]._Exist==false)
                continue;
        cout<<i+1<<")"<<All_Employee[i]._First_Name<<" "<<All_Employee[i]._Last_Name;
        cout<<":$"<<All_Employee[i]._Salary<<endl;
        ++_count;}
        if(_count==4)
            break;
    }_count=0;
//display five top hourly Employee's salary
    cout<<"\n*********** Hourly Employees ************\n";
   for(size_t j{NULL}; j<All_Employee.size(); j++)
    {
        if(All_Employee[j].type==1){
        if(All_Employee[j]._Exist==false)
                continue;
        cout<<j+1<<")"<<All_Employee[j]._First_Name<<" "<<All_Employee[j]._Last_Name;
        cout<<":$"<<All_Employee[j]._Salary<<endl;
         ++_count;}
        if(_count==4){
            break;}
    }  _count=0;
//display five top commission Employee's salary
    cout<<"\n*********** Commission Employees ************\n";
  for(size_t k{NULL}; k<All_Employee.size(); k++)
    {
        if(All_Employee[k].type==2){
        if(All_Employee[k]._Exist==false)
                continue;
        cout<<k+1<<")"<<All_Employee[k]._First_Name<<" "<<All_Employee[k]._Last_Name;
        cout<<"  :$"<<All_Employee[k]._Salary<<endl;
        ++_count;}
        if(_count==4)
            break;
    }
    cout<<"*********************************************\n";
    All_Employee.clear();
    main();
///The end of function.
}
 void _Add_data_to_file()
{


    for(int i{NULL};i<All_Employee.size();i++)
        {
            Info_of_Employee=All_Employee[i];
    ofstream Employee_File;
    Employee_File.open("EmployeeInfo.txt", ios::out| ios::app);
   Employee_File.write((char*)&Info_of_Employee,sizeof(Info_of_Employee));
Employee_File.close();
            }

    All_Employee.clear();
}
//This fun to move the data from file to vector
void _move_from_file()
{
All_Employee.clear();
    ifstream Employee_File;
    Employee_File.open("EmployeeInfo.txt",ios::in);
    while(Employee_File.read((char*)&Info_of_Employee,sizeof(Info_of_Employee)))
    {
           All_Employee.push_back(Info_of_Employee);
    }
     Employee_File.close();
}
