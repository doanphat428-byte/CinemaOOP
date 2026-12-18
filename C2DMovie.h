#pragma once
#include "CMovie.h"

class C2DMovie : public CMovie {
public:
    C2DMovie();
    C2DMovie(const CMyString& id, const CMyString& title, const CMyString& genre, int duration, double basePrice);
    virtual ~C2DMovie();

    CMyString GetFormatType() const override;
    void PrintInfo() const override;
    CMyString ToFileString() const override;
    void FromFileString(const CMyString& line) override;
};