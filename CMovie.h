#pragma once
#include "IPrintable.h"
#include "ISerializable.h"
#include "CMyString.h"
#include "CMyArray.h"
#include <iostream>
using namespace std;
class CMovie:public IPrintable,public ISerializable
{
protected:
    CMyString m_Id;
    CMyString m_Title;
    CMyString m_Genre;
    int m_Duration;       // Thoi luong (phut)
    double m_BasePrice;   //gia ve goc
public:
    CMovie();
    CMovie(const CMyString& id, const CMyString& title, const CMyString& genre, int duration, double basePrice);
    virtual ~CMovie();

    // Getters & Setters
    CMyString GetId() const;
    CMyString GetTitle() const;
    CMyString GetGenre() const;
    int GetDuration() const;
    double GetBasePrice() const;

    void SetId(const CMyString& id);
    void SetTitle(const CMyString& title);
    void SetGenre(const CMyString& genre);
    void SetDuration(int duration);
    void SetBasePrice(double basePrice);

    // Phuong thuc ao tinh gia goc theo dinh dang phim (2D giu nguyen, 3D cong phu thu kinh)
    virtual double GetTicketBasePrice() const;
    virtual CMyString GetFormatType() const = 0;

    // Cai dat tu IPrintable va ISerializable
    virtual void PrintInfo() const override;
    virtual CMyString ToFileString() const override;
    virtual void FromFileString(const CMyString& line) override;

};

