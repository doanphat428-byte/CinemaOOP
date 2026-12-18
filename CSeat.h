#pragma once
#include "CMyString.h"
#include <iostream>
using namespace std;

class CSeat {
private:
    CMyString m_SeatCode;   // Ma ghe, vi du: "A1", "C5"
    CMyString m_Type;       // Loai ghe: "Standard", "VIP", "Couple"
    bool m_IsBooked;        // false: ghe trong, true: da dat

public:
    CSeat();
    CSeat(const CMyString& seatCode, const CMyString& type = "Standard", bool isBooked = false);
    ~CSeat();

    // Getters & Setters
    CMyString GetSeatCode() const;
    CMyString GetType() const;
    bool IsBooked() const;

    void SetSeatCode(const CMyString& seatCode);
    void SetType(const CMyString& type);

    // Nghiep vu thay doi trang thai ghe (co kiem tra ngoai le)
    void Book();
    void CancelBooking();

    // In ky hieu ghe theo dung de: [X] da dat, [V] VIP/Couple trong, [O] thuong trong
    void PrintSymbol() const;
};