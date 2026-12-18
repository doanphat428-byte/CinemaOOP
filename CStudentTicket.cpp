#include "CStudentTicket.h"

CStudentTicket::CStudentTicket():CTicket(),m_StudentId(""),m_DiscountRate(0.0){}
CStudentTicket::CStudentTicket(const CMyString& ticketId, CCustomer* pCustomer, CShowtime* pShowtime,
    const CMyString& seatCode, const CMyString& studentId, double discountRate) :CTicket(ticketId, pCustomer, pShowtime, seatCode) {
    SetStudentId(studentId);
    SetDiscountRate(discountRate);
}


CStudentTicket::~CStudentTicket(){}

CMyString CStudentTicket::GetStudentId() const {
    return m_StudentId;
}
double CStudentTicket::GetDiscountRate() const {
    return m_DiscountRate;
}
void CStudentTicket::SetStudentId(const CMyString& studentId) {
    if (studentId.Trim().Length() == 0) {
        throw std::invalid_argument("CStudenTicket: StudentId khong hop le!");
    }
    m_StudentId = studentId;
}
void CStudentTicket::SetDiscountRate(double discountRate) {
    if (discountRate < 0.0||discountRate>1.0) {
        throw std::invalid_argument("CStudentTicket: Giam khong hop le!");
    }
    m_DiscountRate = discountRate;
}

double CStudentTicket::CalculatePrice() const {
    return GetBaseMoviePrice() * (1.0 - m_DiscountRate);
}

CMyString CStudentTicket::GetTicketType() const {
    return "Student";
}
