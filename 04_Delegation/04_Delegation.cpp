#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Abonent
{
    string name;
    string homePhone;
    string workPhone;
    string mobilePhone;
    string info;
    static int count_abonents;
public:
    static int getCount()
    {
        return count_abonents;
    }
    Abonent() : name("N/A"), homePhone("N/A"), workPhone("N/A"), mobilePhone("N/A"), info("N/A") { count_abonents++; }
    Abonent(string name, string homePhone, string workPhone, string mobilePhone, string info) : name(name), homePhone(homePhone), workPhone(workPhone), mobilePhone(mobilePhone), info(info) {}

    void Print()
    {
        cout << "Name: " << name << endl;
        cout << "Home phone: " << homePhone << endl;
        cout << "Work phone: " << workPhone << endl;
        cout << "Mobile phone: " << mobilePhone << endl;
        cout << "Info: " << info << endl;
        cout << endl;
    }

    void SaveToFile()
    {
        ofstream out("abonent.txt");
        if (out.is_open())
        {
            out << name << endl;
            out << homePhone << endl;
            out << workPhone << endl;
            out << mobilePhone << endl;
            out << info << endl;
            out.close();
        }
    }

    void LoadFromFile()
    {
        ifstream in("abonent.txt");
        if (in.is_open())
        {
            getline(in, name);
            getline(in, homePhone);
            getline(in, workPhone);
            getline(in, mobilePhone);
            getline(in, info);
            in.close();
        }
    }
};

int Abonent::count_abonents = 0;

int main()
{
    cout << "Count abonents : " << Abonent::getCount() << endl;

    Abonent a1;
    a1.Print();
    cout << "Count abonents : " << a1.getCount() << endl;

    Abonent a4("Shevchenko Andriy", "11-22-33", "44-55-66", "0509876543", "Friend");
    a4.Print();
    cout << "Count abonents : " << Abonent::getCount() << endl;

    a4.SaveToFile();

    Abonent a5;
    a5.LoadFromFile();
    a5.Print();

    return 0;
}