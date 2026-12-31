#include<iostream.h>
#include<conio.h>
#include<iomanip.h>
#include<string.h>
#include<fstream.h>
class vehicle
{
protected:
    int id;
    char name[50];
    char type[50];
    char category[50];
    float rent;
    int available;
public:
    vehicle()
    {
	id=0;
	strcpy(name," ");
	strcpy(type," ");
	strcpy(category," ");
	rent=0;
	available=1;
    }
    vehicle(int i,char n[],char t[],char c[],float r)
    {
	id=i;
	strcpy(name,n);
	strcpy(type,t);
	strcpy(category,c);
	rent=r;
	available=1;
    }
    void display()
    {
	cout<<setiosflags(ios::left)
	    <<setw(6)<<id
	    <<setw(18)<<name
	    <<setw(12)<<type
	    <<setw(15)<<category
	    <<setw(10)<<rent
	    <<setw(12);
	if(available==1)
	{
	    cout<<"Available"<<endl;
	}
	else
	{
	    cout<<"Rented"<<endl;
	}
    }
    int getid()
    {
	return id;
    }
    char* getname()
    {
	return name;
    }
    char* gettype()
    {
	return type;
    }
    char* getcategory()
    {
	return category;
    }
    float getrent()
    {
	return rent;
    }
    int getavailability()
    {
	return available;
    }
    void setavailability(int status)
    {
	available=status;
    }
};
class car:public vehicle
{
public:
    car(int i,char n[],char c[],float r)
	:vehicle(i,n,"Car",c,r)
    {
    }
};
class bike:public vehicle
{
public:
   bike(int i,char n[],float r)
    :vehicle(i,n,"Bike","2-Wheeler",r)
{
}
};
class Rental
{
public:
    char customername[30];
    int customerage;
    char mobileno[20];

    int vehicleid;
    char vehiclename[30];
    char vehicletype[30];
    int days;
    float total;
};
//ARRAY //
vehicle vehicles[50];
Rental rentals[50];

int vehiclecount=0;
int rentalcount=0;

// CASE 1 //
// CHECK AVAILABILITY //

void checkavailability()
{
  int i;
  cout<<"--------------------------------------------------------------------\n";
  cout<<"\t\t\t VEHICLE AVAILABILITY\n";
  cout<<"--------------------------------------------------------------------\n";
   cout<<setiosflags(ios::left)
	<<setw(6)<<"ID"
	<<setw(18)<<"Vehicle"
	<<setw(12)<<"Type"
	<<setw(15)<<"Category"
	<<setw(10)<<"Rent"
	<<setw(12)<<"Status"<<endl;

    for(i=0;i<vehiclecount;i++)
    {
	vehicles[i].display();
    }
}
// CASE 2 //
// ADD VEHICLE /

void addvehicle()
{
    int id;
    int i;
    char name[30];
    char type[30];
    char category[20];
    float rent;

    if(vehiclecount>=50)
    {
	cout<<"\nVehicle Storage is Full\n";
	return;
    }
    cout<<"\n------- ADD VEHICLE -------\n";
    cout<<"Enter Vehicle ID: ";
    cin>>id;
	if(id<=0)
	{
    cout<<"\nInvalid Vehicle ID!";
    return;
	}
    for(i=0;i<vehiclecount;i++)
    {
	if(vehicles[i].getid()==id)
	{
	    cout<<"\nVehicle ID Already Exists!"<<endl;
	    return;
	}
    }
    cout<<"Enter Vehicle Name: ";
	cin.ignore();
	cin.getline(name,30);

	cout<<"Enter Vehicle Type: ";
	cin.getline(type,30);

	cout<<"Enter Vehicle Category: ";
	cin.getline(category,20);
    cout<<"Enter Rent Per Day: ";
    cin>>rent;

	if(rent<=0)
	{
    cout<<"\nInvalid Rent Amount!";
    return;
	}

	vehicles[vehiclecount]=vehicle(id,name,type,category,rent);
	vehiclecount++;

    cout<<"\nVehicle Added Successfully!"<<endl;
}

// CASE 3 //
// RENT VEHICLE //

void rentvehicle()
{
    int searchid;
    int i;
	int j;
    int found=0;

    cout<<"\n----------- RENT VEHICLE -----------\n";
    cout<<"Enter Vehicle ID: ";
    cin>>searchid;

    for(i=0;i<vehiclecount;i++)
    {
	if(vehicles[i].getid()==searchid)
	{
	    found=1;
	    if(vehicles[i].getavailability()==0)
	    {
		cout<<"\nSorry! This Vehicle is already rented.";
		return;
	    }
	    if(rentalcount>=50)
	    {
		cout<<"\nRental Records are Full!";
		return;
	    }
// Customer Details //
	    char customername[30];
	    int customerage;
	    char mobileno[20];
	    int days;
	    float total;

	    cout<<"Enter Customer Name: ";
	    cin.ignore();
	    cin.getline(customername,30);

	    cout<<"Enter Customer Age: ";
		cin>>customerage;

		if(customerage<18)
		{
     cout<<"\nCustomer must be 18 or above!";
     return;
		}
	    cout<<"Enter Customer Mobile No: ";
	    cin>>mobileno;

		if(strlen(mobileno)!=10)
		{
   	 cout<<"\nInvalid Mobile Number!";
    	return;
		}

		for(j=0;j<10;j++)
{
    if(mobileno[j]<'0' || mobileno[j]>'9')
    {
        cout<<"\nInvalid Mobile Number!";
        return;
    }
	}
	    cout<<"Enter Number of Days: ";
	    cin>>days;

	    if(days<=0)
	    {
		cout<<"\nInvalid! Number of Days!";
		return;
	    }
	    total=vehicles[i].getrent()*days;

// Display Rental Bill //

	    cout<<"\n-----------------------------\n";
	    cout<<"          RENTAL BILL\n";
	    cout<<"-------------------------------\n";

	    cout<<"\nCustomer Name      : "<<customername;
	    cout<<"\nCustomer Age       : "<<customerage;
	    cout<<"\nCustomer Mobile No : "<<mobileno;

	    cout<<"\nVehicle ID         : "<<vehicles[i].getid();
	    cout<<"\nVehicle Name       : "<<vehicles[i].getname();
	    cout<<"\nVehicle Type       : "<<vehicles[i].gettype();
	    cout<<"\nCategory           : "<<vehicles[i].getcategory();
	    cout<<"\nRent Per Day       : Rs."<<vehicles[i].getrent();
	    cout<<"\nNumber of Days     : "<<days;
	    cout<<"\nTotal Amount       : Rs."<<total;
	    cout<<"\n------------------------------\n";

// Store Rental Record //

	    strcpy(rentals[rentalcount].customername,customername);

	    rentals[rentalcount].customerage=customerage;

	    strcpy(rentals[rentalcount].mobileno,mobileno);

	    rentals[rentalcount].vehicleid=vehicles[i].getid();

	    strcpy(rentals[rentalcount].vehiclename,
		   vehicles[i].getname());

	    strcpy(rentals[rentalcount].vehicletype,
		   vehicles[i].gettype());

	    rentals[rentalcount].days=days;

	    rentals[rentalcount].total=total;

	    rentalcount++;
 // Change Availability //
	    vehicles[i].setavailability(0);

	    cout<<"\nVehicle Rented Successfully!\n";

	    return;
	}
    }
    if(found==0)
    {
	cout<<"\nVehicle Not Found!";
    }
}
//CASE 4 //
// RETURN VEHICLE //

void returnvehicle()
{
    int returnid;
    int i;
    cout<<"\n--------------- RETURN VEHICLE -----------------\n";
    cout<<"Enter Vehicle ID: ";
    cin>>returnid;
    for(i=0;i<vehiclecount;i++)
    {
	if(vehicles[i].getid()==returnid)
	{
	    if(vehicles[i].getavailability()==1)
	    {
		cout<<"\nThis Vehicle is already Available.";
		return;
	    }
	    vehicles[i].setavailability(1);
	    cout<<"\nVehicle Returned Successfully.\n";
	    return;
	}
    }
    cout<<"\nVehicle Not Found.";
}

// CASE 5 //
// SEARCH VEHICLE //

void searchvehicle()
{
    int choice;
    int i;
    int found=0;
    cout<<"\n----- SEARCH VEHICLE ------";
    cout<<"\n1. Search By Vehicle ID";
    cout<<"\n2. Search By Vehicle Name";
    cout<<"\nEnter Choice (1/2): ";
    cin>>choice;
// SEARCH BY ID //
    if(choice==1)
    {
	int searchid;
	cout<<"Enter Vehicle ID:";
	cin>>searchid;

	for(i=0;i<vehiclecount;i++)
	{
	    if(vehicles[i].getid()==searchid)
	    {
		cout<<"--------------------------\n";
		cout<<"    Vehicle Found!";
		cout<<"\n------------------------\n";
		cout<<"Vehicle ID    : "<<vehicles[i].getid();
		cout<<"\nVehicle Name  : "<<vehicles[i].getname();
		cout<<"\nVehicle Type  : "<<vehicles[i].gettype();
		cout<<"\nCategory      : "<<vehicles[i].getcategory();
		cout<<"\nRent Per Day  : Rs."<<vehicles[i].getrent();

		if(vehicles[i].getavailability()==1)
		{
		    cout<<"\nStatus        : Available\n";
		}
		else
		{
		    cout<<"\nStatus        : Rented\n";
		}

		found=1;
		break;
	    }
	}
    }
//SEARCH BY NAME //

    else if(choice==2)
    {
	char searchname[30];

	cout<<"Enter Vehicle Name: ";
	cin.ignore();
	cin.getline(searchname,30);

	for(i=0;i<vehiclecount;i++)
	{
	    if(strcmp(vehicles[i].getname(),searchname)==0)
	    {   cout<<"\n---------------------\n";
		cout<<"    Vehicle Found!";
		cout<<"\n---------------------\n";
		cout<<"Vehicle ID    : "<<vehicles[i].getid();
		cout<<"\nVehicle Name  : "<<vehicles[i].getname();
		cout<<"\nVehicle Type  : "<<vehicles[i].gettype();
		cout<<"\nCategory      : "<<vehicles[i].getcategory();
		cout<<"\nRent Per Day  : Rs."<<vehicles[i].getrent();

		if(vehicles[i].getavailability()==1)
		{
		    cout<<"\nStatus        : Available\n";
		}
		else
		{
		    cout<<"\nStatus        : Rented\n";
		}

		found=1;
		break;
	    }
	}
    }
    else
    {   cout<<"\n---------------------\n";
	cout<<"     Invalid Choice!\n";
	cout<<"\n---------------------\n";
	return;
    }
    if(found==0)
    {
	cout<<"\nVehicle Not Found!\n";
    }
}
//CASE 6 //
// RENTAL BILL RECORDS //

void rentalbill()
{
    int i;
    cout<<"\n=======================================\n";
    cout<<"         RENTAL BILL RECORDS\n";
    cout<<"=======================================\n";
    if(rentalcount==0)
    {
	cout<<"\nNo Rental Records Found!\n";
	return;
    }
    for(i=0;i<rentalcount;i++)
    {
	cout<<"Customer Name  : "<<rentals[i].customername;
	cout<<"\nCustomer Age   : "<<rentals[i].customerage;
	cout<<"\nCustomer Mobile: "<<rentals[i].mobileno;

	cout<<"\nVehicle ID     : "<<rentals[i].vehicleid;
	cout<<"\nVehicle Name   : "<<rentals[i].vehiclename;
	cout<<"\nVehicle Type   : "<<rentals[i].vehicletype;

	cout<<"\nDays           : "<<rentals[i].days;
	cout<<"\nTotal Amount   : Rs."<<rentals[i].total;
	cout<<"\n------------------------------------------------\n";
    }
}
// MAIN //
 void main()
{
    clrscr();
    int choice;

    char swift[]="Swift";
    char ertiga[]="Ertiga";
    char dzire[]="Dzire";
    char activa[]="Activa";
    char royal[]="RoyalEnfield";

    char four[]="4-Seater";
    char six[]="6-Seater";
    char cab[]="Cab";

// Default Vehicles //

    vehicles[vehiclecount++]=car(101,swift,four,1500);
    vehicles[vehiclecount++]=car(102,ertiga,six,2200);
    vehicles[vehiclecount++]=car(103,dzire,cab,1800);
    vehicles[vehiclecount++]=bike(104,activa,700);
    vehicles[vehiclecount++]=bike(105,royal,1200);

    do
    {
	cout<<"\n=====================================";
	cout<<"\n       VEHICLE RENTAL SYSTEM";
	cout<<"\n=====================================";

	cout<<"\n1. Check Vehicle Availability";
	cout<<"\n2. Add Vehicle";
	cout<<"\n3. Rent Vehicle";
	cout<<"\n4. Return Vehicle";
	cout<<"\n5. Search Vehicle";
	cout<<"\n6. Rental Bill";
	cout<<"\n7. Exit";
	cout<<"\nEnter Your Choice: ";
	cin>>choice;
	switch(choice)
	{
	    case 1:
		checkavailability();
		break;

	    case 2:
		addvehicle();
		break;

	    case 3:
		rentvehicle();
		break;

	    case 4:
		returnvehicle();
		break;

	    case 5:
		searchvehicle();
		break;

	    case 6:
		rentalbill();
		break;

	    case 7:
		cout<<"\nThank You for Using Vehicle Rental System!\n";
		break;

	    default:
		cout<<"\nInvalid Choice!";
	}
    }
    while(choice!=7);
    getch();
}