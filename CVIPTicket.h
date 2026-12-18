#pragma once
#include "CTicket.h"

class CVIPTicket : public CTicket {
private:
    double m_Surcharge; // Phu thu ghe VIP/Couple (vi du: 25000 VND)

public:
    CVIPTicket();
    CVIPTicket(const CMyString& ticketId, CCustomer* pCustomer, CShowtime* pShowtime,
        const CMyString& seatCode, double surcharge = 25000.0);
    virtual ~CVIPTicket();

    double GetSurcharge() const;
    void SetSurcharge(double surcharge);

    double CalculatePrice() const override;
    CMyString GetTicketType() const override;
};