#include "CStandardTicket.h"

CStandardTicket::CStandardTicket():CTicket(){}
CStandardTicket::CStandardTicket(const CMyString& ticketId, CCustomer* pCustomer, CShowtime* pShowtime, const CMyString& seatCode) :CTicket(ticketId, pCustomer, pShowtime, seatCode) {};
CStandardTicket::~CStandardTicket() {}

double CStandardTicket::CalculatePrice() const {
	return GetBaseMoviePrice();
}

CMyString CStandardTicket::GetTicketType() const {
	return "Standard";
}
