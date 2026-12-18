#include "CTicket.h"


CTicket::CTicket()
    : m_TicketId(""), m_pCustomer(nullptr), m_pShowtime(nullptr), m_SeatCode("") {
}

CTicket::CTicket(const CMyString& ticketId, CCustomer* pCustomer, CShowtime* pShowtime, const CMyString& seatCode) {
    SetTicketId(ticketId);
    SetCustomer(pCustomer);
    SetShowtime(pShowtime);
    SetSeatCode(seatCode);
}

CTicket::~CTicket() {}

double CTicket::GetBaseMoviePrice() const {
    if (m_pShowtime == nullptr || m_pShowtime->GetMovie() == nullptr) {
        throw std::runtime_error("CTicket: Thieu thong tin suat chieu hoac phim!");
    }
    return m_pShowtime->GetMovie()->GetTicketBasePrice();
}

CMyString CTicket::GetTicketId() const {
    return m_TicketId;
}

CCustomer* CTicket::GetCustomer() const {
    return m_pCustomer;
}

CShowtime* CTicket::GetShowtime() const {
    return m_pShowtime;
}

CMyString CTicket::GetSeatCode() const {
    return m_SeatCode;
}

void CTicket::SetTicketId(const CMyString& ticketId) {
    if (ticketId.Trim().Length() == 0) {
        throw std::invalid_argument("CTicket: Ma ve khong duoc de trong!");
    }
    m_TicketId = ticketId;
}

void CTicket::SetCustomer(CCustomer* pCustomer) {
    if (pCustomer == nullptr) {
        throw std::invalid_argument("CTicket: Con tro khach hang khong duoc rong!");
    }
    m_pCustomer = pCustomer;
}

void CTicket::SetShowtime(CShowtime* pShowtime) {
    if (pShowtime == nullptr) {
        throw std::invalid_argument("CTicket: Con tro suat chieu khong duoc rong!");
    }
    m_pShowtime = pShowtime;
}

void CTicket::SetSeatCode(const CMyString& seatCode) {
    if (seatCode.Trim().Length() == 0) {
        throw std::invalid_argument("CTicket: Ma ghe khong duoc de trong!");
    }
    m_SeatCode = seatCode;
}

void CTicket::PrintInfo() const {
    cout << "Ve: " << m_TicketId
        << " [" << GetTicketType() << "]"
        << " | Khach: " << (m_pCustomer != nullptr ? m_pCustomer->GetFullName() : CMyString("N/A"))
        << " | Phim: " << (m_pShowtime != nullptr && m_pShowtime->GetMovie() != nullptr ? m_pShowtime->GetMovie()->GetTitle() : CMyString("N/A"))
        << " | Suat: " << (m_pShowtime != nullptr ? m_pShowtime->GetStartTime() : CMyString("N/A"))
        << " | Ghe: " << m_SeatCode
        << " | Thanh tien: " << CalculatePrice() << " VND" << endl;
}

CMyString CTicket::ToFileString() const {
    CMyString phone = (m_pCustomer != nullptr) ? m_pCustomer->GetPhone() : CMyString("N/A");
    CMyString showtimeId = (m_pShowtime != nullptr) ? m_pShowtime->GetShowtimeId() : CMyString("N/A");

    return GetTicketType() + "|"
        + m_TicketId + "|"
        + phone + "|"
        + showtimeId + "|"
        + m_SeatCode + "|"
        + CMyString::FromDouble(CalculatePrice());
}