#include "CPerson.h"
CPerson::CPerson() :m_FullName(""), m_Phone("") {}
CPerson::CPerson(const CMyString& fullName, const CMyString& phone) {
	SetFullName(fullName);
	SetPhone(phone);
}

CPerson::~CPerson() {}

CMyString CPerson::GetFullName() const {
	return m_FullName;
}
CMyString CPerson::GetPhone() const {
	return m_Phone;
}

void CPerson::SetFullName(const CMyString& fullName) {
	CMyString trimmed = fullName;
	if (trimmed.Trim().Length() == 0) {
		throw std::invalid_argument("CPerson: Ho ten khong duoc de trong!");
	}
	m_FullName = fullName;
}

void CPerson::SetPhone(const CMyString& phone) {
	CMyString trimmed = phone;
	if (trimmed.Trim().Length() == 0) {
		throw std::invalid_argument("CPerson: So dien thoai khong duoc de trong!");
	}
	m_Phone = phone;
}

void CPerson::PrintInfo() const {
	std::cout << "Ho ten: " << m_FullName << " | SDT: " << m_Phone;
}

CMyString CPerson::ToFileString() const {
	return m_FullName + "|" + m_Phone;
}

void CPerson::FromFileString(const CMyString& line) {
	CMyArray<CMyString> parts = line.Split('|');
	if (parts.GetSize() < 2) {
		throw std::invalid_argument("CPerson: Du lieu dong file khong hop le!");
	}
	SetFullName(parts[0].Trim());
	SetPhone(parts[1].Trim());
}