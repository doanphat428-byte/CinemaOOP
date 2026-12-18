#pragma once
#include"IPrintable.h"
#include"ISerializable.h"
#include"CMyArray.h"
#include"CMyMatrix.h"
#include"CMyString.h"
#include<iostream>
using namespace std;
class CPerson :public IPrintable,public ISerializable {
protected:
    CMyString m_FullName;
    CMyString m_Phone;
public:
    CPerson();
    CPerson(const CMyString& fullName, const CMyString& phone);
    virtual ~CPerson();

    // Getters & Setters (co kiem tra tinh hop le)
    CMyString GetFullName() const;
    CMyString GetPhone() const;

    void SetFullName(const CMyString& fullName);
    void SetPhone(const CMyString& phone);

    // Cai dat tu IPrintable va ISerializable
    virtual void PrintInfo() const override;
    virtual CMyString ToFileString() const override;
    virtual void FromFileString(const CMyString& line) override;
};

