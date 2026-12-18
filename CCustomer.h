#pragma once
#include "CMyString.h"
#include"CMyArray.h"
#include"CPerson.h"
using namespace std;
class CCustomer: public CPerson
{
private:
	CMyString m_MemberTier;
	int m_LoyaltyPoint;
    void updateMemberTier();
public:
    CCustomer();
    CCustomer(const CMyString& fullName, const CMyString& phone, int loyaltyPoints = 0);
    virtual ~CCustomer();

    // Getters & Setters
    int GetLoyaltyPoints() const;
    CMyString GetMemberTier() const;
    //thay doi diem tich luy
    void SetLoyaltyPoints(int points);
    //thay doi hang
    void SetMemberTier(const CMyString& tier);

    // Nghiep vu tich diem & giam gia theo hang the
    //them diem thuong
    void AddPoints(int points);
    //dua vao vip lay ma giam gia
    double GetDiscountRate() const;

    // Ghi de cac ham da hinh tu CPerson
    virtual void PrintInfo() const override;
    virtual CMyString ToFileString() const override;
    virtual void FromFileString(const CMyString& line) override;
};

