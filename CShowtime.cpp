#include "CShowtime.h"
#include <stdexcept>

CShowtime::CShowtime() : m_ShowtimeId(""), m_pMovie(nullptr), m_StartTime("") {}

CShowtime::CShowtime(const CMyString& showtimeId, CMovie* pMovie, const CRoom& room, const CMyString& startTime) {
    SetShowtimeId(showtimeId);
    SetMovie(pMovie);
    SetRoom(room);
    SetStartTime(startTime);
}

CShowtime::~CShowtime() {}

CMyString CShowtime::GetShowtimeId() const {
    return m_ShowtimeId;
}

CMovie* CShowtime::GetMovie() const {
    return m_pMovie;
}

CRoom& CShowtime::GetRoom() {
    return m_Room;
}

const CRoom& CShowtime::GetRoom() const {
    return m_Room;
}

CMyString CShowtime::GetStartTime() const {
    return m_StartTime;
}

void CShowtime::SetShowtimeId(const CMyString& showtimeId) {
    if (showtimeId.Trim().Length() == 0) {
        throw std::invalid_argument("CShowtime: Ma suat chieu khong duoc de trong!");
    }
    m_ShowtimeId = showtimeId;
}

void CShowtime::SetMovie(CMovie* pMovie) {
    if (pMovie == nullptr) {
        throw std::invalid_argument("CShowtime: Con tro phim khong duoc rong!");
    }
    m_pMovie = pMovie;
}

void CShowtime::SetRoom(const CRoom& room) {
    m_Room = room;
}

void CShowtime::SetStartTime(const CMyString& startTime) {
    if (startTime.Trim().Length() == 0) {
        throw std::invalid_argument("CShowtime: Thoi gian bat dau khong duoc de trong!");
    }
    m_StartTime = startTime;
}

void CShowtime::BookSeat(const CMyString& seatCode) {
    m_Room.BookSeat(seatCode);
}

void CShowtime::CancelSeat(const CMyString& seatCode) {
    m_Room.CancelSeat(seatCode);
}

int CShowtime::GetAvailableSeats() const {
    return m_Room.CountAvailableSeats();
}

void CShowtime::PrintInfo() const {
    cout << "Suat: " << m_ShowtimeId
        << " | Phim: " << (m_pMovie != nullptr ? m_pMovie->GetTitle() : CMyString("Chua gan phim"))
        << " (" << (m_pMovie != nullptr ? m_pMovie->GetFormatType() : CMyString("--")) << ")"
        << " | Phong: " << m_Room.GetRoomName()
        << " | Gio: " << m_StartTime
        << " | Ghe trong: " << GetAvailableSeats() << endl;
}