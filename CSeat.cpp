#include "CSeat.h"

CSeat::CSeat() : m_SeatCode(""), m_Type("Standard"), m_IsBooked(false) {}
CSeat::CSeat(const CMyString& seatCode, const CMyString& type, bool isBooked) :m_SeatCode(seatCode), m_Type(type), m_IsBooked(isBooked) {};
CSeat::~CSeat() {};

//getter and setter
CMyString CSeat::GetSeatCode() const {
	return m_SeatCode;
}
CMyString  CSeat::GetType() const {
	return m_Type;
}
bool CSeat::IsBooked() const {
	return  m_IsBooked;
}

void CSeat::SetSeatCode(const CMyString& seatCode) {
	if (seatCode.Trim().Length() == 0) {
		throw std::invalid_argument("CSeat: Ma ngoi khong duoc de trong!");
	}
	m_SeatCode = seatCode;
}

void CSeat::SetType(const CMyString& type) {
	if (type.Trim().Length() == 0) {
		throw std::invalid_argument("CSeat: Loai ghe khong the de trong!");
	}
	m_Type = type;
}

//thay doi trang thai ghe
void CSeat::Book() {
	if (m_IsBooked) {
		throw std::invalid_argument("CSeat: Ghe da co nguoi dat!");
	}
	m_IsBooked = true;
}
void CSeat::CancelBooking() {
	if (!m_IsBooked) {
		throw std::invalid_argument("CSeat: Ghe dang trong ma goi lenh huy!");
	}
	m_IsBooked = false;
}

void CSeat::PrintSymbol() const {
	if (m_IsBooked) {
		cout << "[X]";
	}
	else if (m_Type == "VIP" || m_Type == "Couple") {
		cout << "[V]";
	}
	else {
		cout << "[O]";
	}
}