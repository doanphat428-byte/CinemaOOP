#pragma once    
#include <iostream>
#include "CMyArray.h"
using namespace std;


class CMyString {
private:
    char* m_pData;
    int m_nLength;
    static int MyStrLen(const char* str);
    static char* MyStrCpy(char* dest, const char* src);
	static char* MyStrCat(char* dest, const char* src);
	static int MyStrCmp(const char* str1, const char* str2);

public:
    // Cac ham khoi tao va huy (Rule of Three)
    CMyString();
    CMyString(const char* str);
    CMyString(const CMyString& other);
    ~CMyString();

    // Nap chong toan tu gan
    CMyString& operator=(const CMyString& other);
    CMyString& operator=(const char* str);
    
    // Nap chong toan tu noi chuoi`
    CMyString operator+(const CMyString& other) const;
    CMyString& operator+=(const CMyString& other);
    friend CMyString operator+(const char* lhs, const CMyString& rhs);

    // Nap chong toan tu truy xuat ky tu co kiem tra bien
    char& operator[](int index);
    const char& operator[](int index) const;

    // Nap chong toan tu so sanh tu dien
    bool operator==(const CMyString& other) const;
    bool operator!=(const CMyString& other) const;
    bool operator<(const CMyString& other) const;
    bool operator>(const CMyString& other) const;

    // Nap chong toan tu nhap xuat luong
    friend ostream& operator<<(ostream& os, const CMyString& str);
    friend istream& operator>>(istream& is, CMyString& str);

    // Cac phuong thuc tien ich bat buoc
    int Length() const;
    const char* CStr() const;
    bool IsEmpty() const;

    CMyString SubString(int start, int count) const;
    CMyString ToUpper() const;
    CMyString ToLower() const;
    CMyString Trim() const;
    int Find(const CMyString& sub, int startPos = 0) const;
    CMyArray<CMyString> Split(char delimiter) const;

    // Cac phuong thuc ho tro chuyen doi du lieu va doc dong
    int ToInt() const;
    double ToDouble() const;
    static CMyString FromInt(int value);
    static CMyString FromDouble(double value, int precision = 0);
    static CMyString ReadLine(istream& is);
};