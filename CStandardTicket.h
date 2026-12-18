#pragma once
#include "CTicket.h"

class CStandardTicket : public CTicket {
public:
    CStandardTicket();
    CStandardTicket(const CMyString& ticketId, CCustomer* pCustomer, CShowtime* pShowtime, const CMyString& seatCode);
    virtual ~CStandardTicket();

    double CalculatePrice() const override;
    CMyString GetTicketType() const override;
};