#include <iostream>
#include "C2DMovie.h"
#include "C3DMovie.h"
#include "CSeat.h"
using namespace std;

int main() {
    try {
        CMovie* m1 = new C2DMovie("M01", "Lat Mat 8", "Hai - Gia dinh", 120, 90000);
        CMovie* m2 = new C3DMovie("M02", "Avatar 3", "Vien tuong", 180, 120000, 30000, "Dolby Atmos");

        m1->PrintInfo();
        cout << "Gia ve thuc te M01: " << m1->GetTicketBasePrice() << endl;

        m2->PrintInfo();
        cout << "Gia ve thuc te M02: " << m2->GetTicketBasePrice() << endl;

        CSeat s1("A1", "VIP", false);
        s1.PrintSymbol(); // In ra [V]
        s1.Book();
        s1.PrintSymbol(); // In ra [X]
        cout << endl;

        delete m1;
        delete m2;
    }
    catch (const exception& ex) {
        cout << "Loi: " << ex.what() << endl;
    }
    return 0;
}