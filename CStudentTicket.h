#pragma once
#include "CTicket.h"

class CStudentTicket : public CTicket {
private:
    CMyString m_StudentId;  // Ma so sinh vien / hoc sinh
    double m_DiscountRate;  // Ty le giam gia (mac dinh 0.20 = 20%)

public:
    CStudentTicket();
    CStudentTicket(const CMyString& ticketId, CCustomer* pCustomer, CShowtime* pShowtime,
        const CMyString& seatCode, const CMyString& studentId, double discountRate = 0.20);
    virtual ~CStudentTicket();

    CMyString GetStudentId() const;
    double GetDiscountRate() const;
    void SetStudentId(const CMyString& studentId);
    void SetDiscountRate(double discountRate);

    double CalculatePrice() const override;
    CMyString GetTicketType() const override;
};