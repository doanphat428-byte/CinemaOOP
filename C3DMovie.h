#pragma once
#include "CMovie.h"

class C3DMovie : public CMovie {
private:
    double m_GlassesSurcharge;   // Phu thu kinh 3D
    CMyString m_AudioFormat;     // Dinh dang am thanh (Dolby Atmos, IMAX...)

public:
    C3DMovie();
    C3DMovie(const CMyString& id, const CMyString& title, const CMyString& genre, int duration, double basePrice,
    double glassesSurcharge, const CMyString& audioFormat);
    virtual ~C3DMovie();

    // Getters & Setters
    double GetGlassesSurcharge() const;
    CMyString GetAudioFormat() const;

    void SetGlassesSurcharge(double surcharge);
    void SetAudioFormat(const CMyString& audioFormat);

    // Ghi de da hinh
    virtual double GetTicketBasePrice() const override;
    virtual CMyString GetFormatType() const override;
    virtual void PrintInfo() const override;
    virtual CMyString ToFileString() const override;
    virtual void FromFileString(const CMyString& line) override;
};