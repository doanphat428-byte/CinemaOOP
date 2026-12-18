#include "CCustomer.h"
void CCustomer::updateMemberTier() {
	if (m_LoyaltyPoint >= 1000) {
		m_MemberTier = "VIP";
	}
	else if (m_LoyaltyPoint >= 500) {
		m_MemberTier = "Gold";
	}
	else if (m_LoyaltyPoint >= 200) {
		m_MemberTier = "Silver";
	}
	else {
		m_MemberTier = "Standard";
	}
}
CCustomer::CCustomer() :CPerson(), m_MemberTier("Standard"), m_LoyaltyPoint(0) {}
CCustomer::CCustomer(const CMyString& fullName, const CMyString& phone, int loyaltyPoints) :CPerson(fullName, phone) {
	SetLoyaltyPoints(loyaltyPoints);
}
CCustomer::~CCustomer() {}

int CCustomer::GetLoyaltyPoints() const{
	return m_LoyaltyPoint;
}

CMyString CCustomer::GetMemberTier() const {
	return m_MemberTier;
}

void CCustomer::SetLoyaltyPoints(int points) {
	if (points < 0) {
		throw std::invalid_argument("CCustomer: Diem nhap vao bi am!");
	}
	m_LoyaltyPoint = points;
	updateMemberTier();
}

void CCustomer::SetMemberTier(const CMyString& tier) {
	if (tier.Trim().Length() == 0) {
		throw std::invalid_argument("CCustomer: Hang la chuoi rong!");
	}
	m_MemberTier = tier;
}


void CCustomer::AddPoints(int points) {
	if (points < 0) {
		throw std::invalid_argument("CCustomer: Diem nhap vao bi am!");
	}
	m_LoyaltyPoint += points;
	updateMemberTier();
}

double CCustomer::GetDiscountRate() const {
	if (m_MemberTier == "VIP") {
		return 0.15; // Giam 15%
	}
	if (m_MemberTier == "Gold") {
		return 0.10; // Giam 10%
	}
	if (m_MemberTier == "Silver") {
		return 0.05; // Giam 5%
	}
	return 0.0;      // Hang Standard: khong giam (0%)
}

void CCustomer::PrintInfo() const {
	CPerson::PrintInfo();
	cout << " | Diem tich luy: " << m_LoyaltyPoint << " | Hang: " << m_MemberTier << endl;
}

CMyString CCustomer::ToFileString() const {
	return CPerson::ToFileString() + "|" + CMyString::FromInt(m_LoyaltyPoint) + "|" + m_MemberTier;
}

void CCustomer::FromFileString(const CMyString& line) {
	CMyArray<CMyString>parts = line.Split('|');
	if (parts.GetSize() < 4) {
		throw std::invalid_argument("CCustomer: Du lieu dau vao khong hop le!");
	}
	CPerson::FromFileString(line);
	SetLoyaltyPoints(parts[2].Trim().ToInt());
	SetMemberTier(parts[3].Trim());
 
}
