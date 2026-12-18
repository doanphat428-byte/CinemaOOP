#include "CStaff.h"
CStaff::CStaff():CPerson(),m_Id(""),m_Shift(""){}

CStaff::CStaff(const CMyString& id, const CMyString& fullName, const CMyString& phone, const CMyString& shift)
	:CPerson(fullName, phone) {
	if (shift.Trim().Length() == 0||id.Trim().Length()==0) {
		throw std::invalid_argument("CStaff: Du lieu khong hop le!");
	}
	m_Id = id;
	m_Shift = shift;
}

CStaff::~CStaff(){}

CMyString CStaff::GetId() const {
	return m_Id;
}
CMyString CStaff::GetShift() const {
	return m_Shift;
}

void CStaff::SetId(const CMyString& id) {
	if (id.Trim().Length() == 0) {
		throw std::invalid_argument("CStaff: Du lieu khong hop le!");
	}
	m_Id = id;
}

void CStaff::SetShift(const CMyString& shift) {
	if (shift.Trim().Length() == 0) {
		throw std::invalid_argument("CStaff: Du lieu khong hop le!");
	}
	m_Shift = shift;
}

void CStaff::PrintInfo() const {
	CPerson::PrintInfo();
	cout << " | Ma: " << m_Id << " | Ca lam: " << m_Shift << endl;
}

CMyString CStaff::ToFileString()const {
	return CPerson::ToFileString() + "|" + m_Id + "|" + m_Shift;
}
void CStaff::FromFileString(const CMyString& line) {
	CMyArray<CMyString>parts = line.Split('|');
	if (parts.GetSize() < 4) {
		throw std::invalid_argument("CCustomer: Du lieu dau vao khong hop le!");
	}
	CPerson::FromFileString(line);
	SetId(parts[2].Trim());
	SetShift(parts[3].Trim());
}