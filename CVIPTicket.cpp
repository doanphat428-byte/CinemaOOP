#include "CVIPTicket.h"
#include <stdexcept>

CVIPTicket::CVIPTicket() : CTicket(), m_Surcharge(25000.0) {}

CVIPTicket::CVIPTicket(const CMyString& ticketId, CCustomer* pCustomer, CShowtime* pShowtime,
    const CMyString& seatCode, double surcharge)
    : CTicket(ticketId, pCustomer, pShowtime, seatCode) {
    SetSurcharge(surcharge);
}

CVIPTicket::~CVIPTicket() {}

double CVIPTicket::GetSurcharge() const {
    return m_Surcharge;
}

void CVIPTicket::SetSurcharge(double surcharge) {
    if (surcharge < 0.0) {
        throw std::invalid_argument("CVIPTicket: Phu thu ghe VIP khong duoc am!");
    }
    m_Surcharge = surcharge;
}

double CVIPTicket::CalculatePrice() const {
    return GetBaseMoviePrice() + m_Surcharge;
}

CMyString CVIPTicket::GetTicketType() const {
    return "VIP";
}