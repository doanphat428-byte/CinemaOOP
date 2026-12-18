#pragma once
#include "IPrintable.h"
#include "CCustomer.h"
#include "CShowtime.h"
#include "CMyString.h"
#include <iostream>
using namespace std;

class CTicket : public IPrintable {
protected:
    CMyString m_TicketId;       // Ma ve, vi du: "TK01"
    CCustomer* m_pCustomer;     // Khach hang mua ve (Aggregation - khong delete)
    CShowtime* m_pShowtime;     // Suat chieu (Aggregation - khong delete)
    CMyString m_SeatCode;       // Ma ghe da dat, vi du: "B4"

    // Ham ho tro lay gia goc cua phim tu suat chieu (co kiem tra nullptr)
    double GetBaseMoviePrice() const;

public:
    CTicket();
    CTicket(const CMyString& ticketId, CCustomer* pCustomer, CShowtime* pShowtime, const CMyString& seatCode);
    virtual ~CTicket();

    // Getters & Setters
    CMyString GetTicketId() const;
    CCustomer* GetCustomer() const;
    CShowtime* GetShowtime() const;
    CMyString GetSeatCode() const;

    void SetTicketId(const CMyString& ticketId);
    void SetCustomer(CCustomer* pCustomer);
    void SetShowtime(CShowtime* pShowtime);
    void SetSeatCode(const CMyString& seatCode);

    // Ham thuan ao bat buoc cac lop con ghi de
    virtual double CalculatePrice() const = 0;
    virtual CMyString GetTicketType() const = 0;

    // In thong tin ve & xuat chuoi luu file
    void PrintInfo() const override;
    virtual CMyString ToFileString() const;
};