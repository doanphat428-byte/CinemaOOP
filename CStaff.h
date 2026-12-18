#pragma once
#include"CPerson.h"
using namespace std;
class CStaff:public CPerson
{
private:
	CMyString m_Id;
	CMyString m_Shift;
public:
    CStaff();
    CStaff(const CMyString& id, const CMyString& fullName, const CMyString& phone, const CMyString& shift);
    virtual ~CStaff();

    // Getters & Setters
    CMyString GetId() const;
    CMyString GetShift() const;

    void SetId(const CMyString& id);
    void SetShift(const CMyString& shift);

    // Ghi de cac phuong thuc da hinh tu CPerson
    virtual void PrintInfo() const override;
    virtual CMyString ToFileString() const override;
    virtual void FromFileString(const CMyString& line) override;
};

