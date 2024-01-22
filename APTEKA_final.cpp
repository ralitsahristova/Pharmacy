#include <iostream>
#include <fstream>
#include <math.h>
#include <iomanip>
#include <string.h>
using namespace std;
struct de
{
	char name[10];
	int year;
	double price;
	int date;
	int amount;
};

void input(ofstream &outf)
{
	de r;
	outf.open("APTEKA.cpp");
	cout<<"name year price date amount:"<<endl;
	while(cin>>r.name>>r.year>>r.price>>r.date>>r.amount)
	{
		outf.write((char*)(&r), sizeof(de));
	}
	outf.close();
}

void print(ifstream &inf)
{
	de d;
	inf.open("APTEKA.cpp");
	while(inf.read((char*)(&d), sizeof(de)))
	{
		cout<<d.name<<" "<<d.year<<" "<<d.price<<" "<<d.date<<" "<<d.amount<<endl;
	}
	inf.close();
}


void add(fstream &f)
{
	de r;
	f.open("APTEKA.cpp", ios::app);
	while(cin>>r.name>>r.year>>r.price>>r.date>>r.amount)
	{
		f.write((char*)(&r), sizeof(de));
	}
	f.close();
}

void search(ifstream &inf, string name)
{
	de d;
	inf.open("APTEKA.cpp");
	
	int h = 0;
	int len = inf.tellg() / sizeof(de);
	while(inf.read((char*)(&d), sizeof(de)))
	{
		h = 0;
		
		for(int i=0; i < name.length(); i++)
		{
			if(d.name[i] != name[i]) h++;
		}
		
		if(h <= 2)
			cout<<d.name<<" "<<d.year<<" "<<d.price<<" "<<d.date<<" "<<d.amount<<endl;
	}
	
	inf.close();
}

void Num_med(ifstream &inf)
{
	int s = 0;
	de d;
	inf.open("APTEKA.cpp");
	while(inf.read((char*)(&d), sizeof(de)))
	{
		s += d.amount;
	}
	cout<<"medicine available: "<<s<<endl;
	inf.close();
}

void Sort(fstream &f)
{
	f.open("APTEKA.cpp");
	de a;
	de b;

	f.seekg(0, ios::end);

	int len = f.tellg() / sizeof(de);

	f.seekg(0, ios::beg);
	
	for (int  i = 0;i<len;i++)
	{
		for (int j = i+1 ; j<len;j++)
		{
			f.seekg(i*sizeof(de), ios::beg);
			f.read((char*)&a, sizeof(de));

			f.seekg(j*sizeof(de), ios::beg);
			f.read((char*)&b, sizeof(de));
			
			if (a.year > b.year)
			{
				f.seekp(i*sizeof(de), ios::beg);
				f.write((char*)&b, sizeof(de));

				f.seekp(j*sizeof(de), ios::beg);
				f.write((char*)&a, sizeof(de));
			}
		}
	}
	cout<<endl;
	f.close();
}


void Price_filter(ifstream &inf)
{
	int br = 0;
	de d;
	inf.open("APTEKA.cpp");
	while(inf.read((char*)(&d), sizeof(de)))
	{
		if(d.price > 3.45)
		{
			cout<<d.name<<" "<<d.price<<endl;
			br++;
		}
	}
	cout<<"br = "<<br<<endl;
	inf.close();
}



int main()
{
	de d;
	int k, br, rgod;
	string name;
	cout<<"-------------- APTEKA --------------"<<endl;

	cout<<"1) Input "<<endl;
	cout<<"2) Print "<<endl;
	cout<<"3) Add "<<endl;
	cout<<"4) Search "<<endl;
	cout<<"5) Number of medicine available "<<endl;
	cout<<"6) Sort by year "<<endl;
	cout<<"7) Medicine > 3.45lv "<<endl; 
	cout<<"8) END "<<endl;
	
	ifstream inf; ofstream outf; fstream f;
	do
	{
		cout<<"TYPE num--> ";
		cin>>k; 
		cout<<endl;
		switch(k)
		{			case 1: input(outf); break;
			case 2: print(inf); break;
			case 3: 
			    {
				    add(f);
				    print(inf);
			    }
			    break;
			case 4:
				{
					cout<<"name: "; cin>>name;
					search(inf, name);
				}
				break;	
			case 5: Num_med(inf); break;
			case 6: 
				{
				Sort(f);
				print(inf);
				} 
				break;
			case 7: Price_filter(inf); break;
			case 8: cout<<"END";	
			}
	}
	while((k<1)||(k>9));
	cout<<endl;
}
/*
Aspirin 2001 0.30 2004 500
Nospa 2000 1.40 2006 200
Nurofen 2002 3.60 2004 100
Buskulizin 2003 4.10 2007 400
Inufren 1999 4.10 2003 150
Eterol 2002 2.60 2001 600
GinkoPrim 2000 3.40 2002 200
Acefin 1999 0.50 2004 300
Analgin 2001 3.50 2003 500
*/
