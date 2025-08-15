/*
==========================================
    Cineplex Management System

    Concept Of Oops Used:
    - Classes and Objects
    - Inheritance
    - File Handling
    - Data Abstraction
    - Pure Virtual Functions
    - Polymorphism
    - Abstract Class
==========================================
*/
#include <iostream>
#include <string>
#include <fstream>
#include <windows.h>
#include <iomanip>
#include <conio.h>
using namespace std;
// class for movie adding
class Movie
{
public:
    char title[50];
    int duration;
    double ticketPrice;
    int screen;
    int seat[100];

    Movie() {} // Default constructor

    Movie(int s, const char *t, int d, int price) // Constructor to initialize movie details
    {
        screen = s;
        strncpy(title, t, 49);
        duration = d;
        ticketPrice = price;
        for (int i = 0; i < 100; i++)
        {
            seat[i] = 0;
        }
    }

} s[4], temp;

void center()
{
    cout << "\n\n\n\n\n\n\n\n\n";
}

class Interface
{
public:
    void screenoptions()
    {
        center();
        cout << setw(100) << "===============================================" << endl;
        cout << setw(100) << "||           Press 1 for Screen 1            ||" << endl;
        cout << setw(100) << "||           Press 2 for Screen 2            ||" << endl;
        cout << setw(100) << "||           Press 3 for Screen 3            ||" << endl;
        cout << setw(100) << "||           Press 4 for Screen 4            ||" << endl;
        cout << setw(100) << "===============================================" << endl;
    }

    void adm_user()
    {
        center();
        cout << setw(120) << "==============================================================================" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                      PRESS 1 FOR ADMIN INTERFACE                         ||" << endl;
        cout << setw(120) << "||                      PRESS 2 FOR USER INTERFACE                          ||" << endl;
        cout << setw(120) << "||                      PRESS 3 FOR EXIT                                    ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "==============================================================================" << endl;
    }

    void display()
    {
        system("CLS");
        center();
        cout << setw(120) << "==============================================================================" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                     WELCOME TO CINEPLEX MANAGEMENT                       ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "==============================================================================" << endl;
        system(" COLOR 13 ");
        Sleep(1000);
    }

    virtual void ad_us() = 0;

    virtual void menu() = 0;
};

void seat_printing()
{
    string t;
    ifstream ptr("data.bin", ios::binary | ios::in);
    while (ptr.read((char *)&temp, sizeof(temp)))
    {
        cout << "Screen " << temp.screen << ". " << endl;
        cout << "Movie Name: " << temp.title << endl
             << endl;
        for (int i = 0; i < 100; i++)
        {
            cout << temp.seat[i] << " ";
            if ((i + 1) % 10 == 0)
            {
                cout << endl;
            }
        }
    }
    ptr.close();
    getch();
}

void save(int n)
{
    ifstream in("data.bin", ios::binary | ios::in);
    ofstream seats("seat.bin", ios::binary | ios::app);
    ofstream out("data.bin", ios::binary | ios::app);
    while (in.read((char *)&temp, sizeof(temp)))
    {
        if (temp.screen == n)
        {
            cout << setw(60) << "Screen " << n << " already have movie" << endl;
            in.close();
            Sleep(1500);
            goto loc3;
        }
    }
    in.close();
    out.write((char *)&s[n - 1], sizeof(s[n - 1]));
    cout << setw(83) << "Movies saved successfully.\n";
    Sleep(1500);
loc3:
    seats.close();
    out.close();
}

class user : public Interface
{
public:
    void payment_method()
    {
        int option;
        string transactionID;
        cout << endl;
        cout << "\n\n\n";
        cout << "Choose Online Payment Method:\n";
        cout << "1. Paytm\n";
        cout << "2. Google Pay\n";
        cout << "3. PhonePe\n";
        cout << "Enter your choice: ";
        cin >> option;
        switch (option)
        {
        case 1:
            cout << "Enter your Paytm transaction ID: ";
            cin >> transactionID;
            cout << "Processing payment through Paytm with transaction ID: " << transactionID << endl;
            break;
        case 2:
            cout << "Enter your Google Pay transaction ID: ";
            cin >> transactionID;
            cout << "Processing payment through Google Pay with transaction ID: " << transactionID << endl;
            break;
        case 3:
            cout << "Enter your PhonePe transaction ID: ";
            cin >> transactionID;
            cout << "Processing payment through PhonePe with transaction ID: " << transactionID << endl;
            break;
        default:
            cout << "Invalid payment option!" << endl;
            return;
        }
        Sleep(3000);
        cout << "Payment successful!" << endl;
        getch();
    }

    void menu()
    {
        system("cls");
        center();
        cout << setw(100) << "================================================" << endl;
        cout << setw(100) << "||           Press 1 for book ticket          ||" << endl;
        cout << setw(100) << "||           Press 2 for veiw screen          ||" << endl;
        cout << setw(100) << "||           Press 3 for veiw ticket          ||" << endl;
        cout << setw(100) << "||           Press 4 for giving feedback      ||" << endl;
        cout << setw(100) << "||           Press 5 Exit                     ||" << endl;
        cout << setw(100) << "================================================" << endl;
    }

    void print();

    void feedback()
    {
        ofstream out("feedback.bin", ios::binary | ios::app);
        string feed;
        cout << "Enter your Feedback : ";
        getline(cin, feed);
        out << feed << "\n";
        out.close();
    }

    void booking();

    void userselection();

    void ad_us()
    {
        cout << setw(120) << "==============================================================================" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                                  USER                                    ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "==============================================================================" << endl;
    }
};

void user::print()
{
    ifstream in("data.bin", ios::binary);
    string st;
    Movie temp;
    while (in.read((char *)&temp, sizeof(temp)))
    {
        cout << temp.screen << ".) " << temp.title << endl;
        cout << "Dauration :" << temp.duration << endl;
        cout << "Ticket price :" << temp.ticketPrice << endl;
        cout << endl;
    }
    getch();
    in.close();
}

void user::booking()
{
    system("CLS");
    string name;
    int numTickets;
    int totalAmount;
    int seatnumber;
    screenoptions();
    int select_screen;
    char ch;
    ch = getch();
    select_screen = ch - '0';
    ofstream out((select_screen - 1) + "booking_data.bin");
    cout << setw(80) << "Enter your name: ";
    getline(cin, name);
    out << "the name is :" << name << "\n";
    cout << setw(80) << "Enter the number of tickets: ";
    cin >> numTickets;
    out << "ticket number is : ";
    int flag = 0;
    fstream ptr("data.bin", ios::binary | ios::out | ios::in);
    while (ptr.read((char *)&temp, sizeof(temp)))
    {
        if (select_screen == temp.screen)
        {
            flag = 1;
            break;
        }
    }
    if (flag == 0)
    {
        cout << "Screen not found" << endl;
    }
    else
    {
        for (int k = 0; k < numTickets; k++)
        {
        loc5:
            cout << "Enter seat no. :";
            cin >> seatnumber;
            if (seatnumber < 1 || seatnumber > 100)
            {
                cout << "Invalid Seat" << endl;
                goto loc5;
            }
            if (temp.seat[seatnumber - 1] != 0)
            {
                cout << "Seat is already booked " << endl;
                goto loc5;
            }
            else
            {
                temp.seat[seatnumber - 1] = 1;
                cout << "Seat has been booked" << endl;
            }
        }
    }
    int p = ptr.tellp();
    ptr.seekg(p - sizeof(temp));
    ptr.write((char *)&temp, sizeof(temp));
    totalAmount = numTickets * temp.ticketPrice;
    out << "\nthe totalAmount is :" << totalAmount << "\n";
    cout << "\n\n\n";
    cout << setw(90) << "-------- Movie Ticket Booking Details --------" << endl;
    cout << setw(70) << "Name: " << name << endl;
    cout << setw(70) << "Movie: " << temp.title << endl;
    cout << setw(70) << "Number of tickets: " << numTickets << endl;
    cout << setw(72) << "Price per ticket: Rs" << temp.ticketPrice << endl;
    cout << setw(72) << "Total amount: Rs" << totalAmount << endl;
    cout << setw(90) << "----------------------------------------------" << endl;
    payment_method();
    ptr.close();
    out.close();
}

void user::userselection()
{
    while (1)
    {
        menu();
        char select;
        select = getch();
        switch (select)
        {
        case '1':
            booking();
            break;
        case '2':
            print();
            break;
        case '3':
            seat_printing();
            break;
        case '4':
            feedback();
            break;
        case '5':
            exit(0);
        default:
            cout << "Please enter the above options " << endl;
            Sleep(1000);
        }
    }
}

class admin : public Interface
{
    string loginUser, loginPass;
    const string username = "anurag";
    const string password = "123";

public:
    void menu()
    {
        system("CLS");
        center();
        cout << setw(110) << "====================================================================" << endl;
        cout << setw(110) << "||               Press 1 for insert  movie                        ||" << endl;
        cout << setw(110) << "||               Press 2 for delete  movie                        ||" << endl;
        cout << setw(110) << "||               Press 3 Availabity  of ticket                    ||" << endl;
        cout << setw(110) << "||               Press 4 for feedbacks                            ||" << endl;
        cout << setw(110) << "||               Press 5 for Information                          ||" << endl;
        cout << setw(110) << "||               Press 6 Exit                                     ||" << endl;
        cout << setw(110) << "====================================================================" << endl;
    }

    void print_feedback();

    void deleting_screen();

    void printing_booking_data();

    void screen()
    {
    loc2:
        system("CLS");
        char title1[50];
        int dura;
        int ticket;
        screenoptions();
        char choice;
        choice = getch();
        int select_screen = choice - '0';
        if (select_screen < 1 || select_screen > 4)
        {
            cout << "Invalid choice. " << endl;
            Sleep(1500);
            goto loc2;
        }
        system("CLS");
        center();
        cin.ignore();
        cout << setw(80) << "Enter the movie title : ";
        cin.getline(title1, 50);
        cout << setw(80) << "Enter the duration (in minutes) : ";
        cin >> dura;
        cout << setw(80) << "Enter the price of ticket : ";
        cin >> ticket;
        cout << select_screen;
        s[select_screen - 1] = Movie(select_screen, title1, dura, ticket); // constructor of movie class
        save(select_screen);
    }

    void admin_menu();

    bool login(const string &user, const string &pass)
    {
        if (user == username && pass == password)
        {
            return true;
        }
        return false;
    }

    void ad_us()
    {
        cout << setw(120) << "==============================================================================" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                                  ADMIN                                   ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "||                                                                          ||" << endl;
        cout << setw(120) << "==============================================================================" << endl;
    }

    void log()
    {
    loc1:
        system("cls");
        ad_us();
        center();
        cout << setw(80) << "Enter username: ";
        cin >> loginUser;
        cout << setw(80) << "Enter password: ";
        cin >> loginPass;
        if (login(loginUser, loginPass))
        {
            cout << setw(89) << "!!! Login successful !!!\n";
            Sleep(1500);
            admin_menu();
        }
        else
        {
            cout << setw(89) << "Invalid username or password.";
            Sleep(1500);
            goto loc1;
        }
    }
};

void admin::print_feedback()
{
    string st;
    int c = 0;
    int i = 1;
    ifstream in("feedback.bin", ios::binary);
    cout << "Feedbacks :" << endl;
    while (getline(in, st))
    {
        cout << i << ".) ";
        cout << st << endl;
        c++;
        i++;
    }
    if (c == 0)
    {
        cout << "No feedbacks available." << endl;
    }
    getch();
}

void admin::deleting_screen()
{
    system("cls");
    screenoptions();
    int flag = 0;
    int select_screen;
    char ch = getch();
    select_screen = ch - '0';
    fstream fptr("data.bin", ios::binary | ios::in | ios::out | ios::ate);
    ofstream fptr1("temp.bin", ios::binary | ios::out);
    int count = fptr.tellp() / sizeof(s[1]);
    fptr.seekg(0);
    while (fptr.read((char *)&temp, sizeof(temp)))
    {
        if (select_screen != temp.screen)
        {
            fptr1.write((char *)&temp, sizeof(temp));
            flag++;
        }
    }
    fptr.close();
    fptr1.close();
    ofstream out("data.bin", ios::binary);
    ifstream in("temp.bin", ios::binary);
    if (flag == count)
    {
        cout << setw(86) << "Nothing to delete." << endl;
        Sleep(1500);
    }
    else
    {
        while (in.read((char *)&temp, sizeof(temp)))
        {
            out.write((char *)&temp, sizeof(temp));
        }
        cout << setw(90) << "Movie has been deleted." << endl;
        Sleep(1500);
    }
    fptr.close();
    fptr1.close();
}

void admin::printing_booking_data()
{
    int s;
    int c = 0;
loc6:
    system("cls");
    screenoptions();
    char ch = getch();
    s = ch - '0';
    if (s < 1 || s > 4)
    {
        cout << "Choose from above options" << endl;
        goto loc6;
    }
    string st;
    ifstream in((s - 1) + "booking_data.bin");
    while (getline(in, st))
    {
        cout << st << endl;
        c++;
    }
    if (c == 0)
    {
        cout << "No data available" << endl;
    }
    getch();
}

void admin::admin_menu()
{
    while (1)
    {
        menu();
        char admin_select;
        admin_select = getch();
        switch (admin_select)
        {
        case '1':
            screen();
            break;
        case '2':
            deleting_screen();
            break;
        case '3':
            seat_printing();
            break;
        case '4':
            print_feedback();
            break;
        case '5':
            printing_booking_data();
            break;
        case '6':
            exit(0);
        default:
            cout << "Please enter from above the options";
            Sleep(1500);
        }
    }
}

void choose()
{
    admin I;
    user u;
    I.display();
    Sleep(3000);
    char choice;
    while (1)
    {
        system("CLS");
        system("color 13");
        I.adm_user();
        choice = getch();
        switch (choice)
        {
        case '1':
            I.log();
            Sleep(3000);
            break;
        case '2':
            u.userselection();
            Sleep(3000);
            break;
        case '3':
            cout << "Exiting...." << endl;
            exit(0);
        default:
            cout << "Please enter form the above 2 options. ";
            Sleep(1000);
        }
    }
}

int main()
{
    choose();
}
