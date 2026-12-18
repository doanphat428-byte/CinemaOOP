#pragma once
#include "IPrintable.h"
#include "CMovie.h"
#include "CRoom.h"
#include "CMyString.h"
#include <iostream>
using namespace std;

class CShowtime : public IPrintable {
private:
    CMyString m_ShowtimeId;   // Ma suat chieu, vi du: "ST01"
    CMovie* m_pMovie;         // Con tro da hinh tro toi phim (C2DMovie hoac C3DMovie)
    CRoom m_Room;             // Ban sao so do ghe rieng cho suat chieu nay
    CMyString m_StartTime;    // Thoi gian chieu, vi du: "19:30 16/12/2026"

public:
    CShowtime();
    CShowtime(const CMyString& showtimeId, CMovie* pMovie, const CRoom& room, const CMyString& startTime);
    virtual ~CShowtime();

    // Getters & Setters
    CMyString GetShowtimeId() const;
    CMovie* GetMovie() const;
    CRoom& GetRoom();
    const CRoom& GetRoom() const;
    CMyString GetStartTime() const;

    void SetShowtimeId(const CMyString& showtimeId);
    void SetMovie(CMovie* pMovie);
    void SetRoom(const CRoom& room);
    void SetStartTime(const CMyString& startTime);

    // Nghiep vu dat / huy ghe trong suat chieu
    void BookSeat(const CMyString& seatCode);
    void CancelSeat(const CMyString& seatCode);
    int GetAvailableSeats() const;

    // Cai dat tu IPrintable
    void PrintInfo() const override;
};