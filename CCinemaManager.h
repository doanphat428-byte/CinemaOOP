#pragma once
#include "CMyString.h"
#include "CMyArray.h"
#include "CPerson.h"
#include "CCustomer.h"
#include "CStaff.h"
#include "CMovie.h"
#include "C2DMovie.h"
#include "C3DMovie.h"
#include "CRoom.h"
#include "CShowtime.h"
#include "CTicket.h"
#include "CStandardTicket.h"
#include "CVIPTicket.h"
#include "CStudentTicket.h"
#include<fstream>
class CCinemaManager {
private:
    CMyArray<CPerson*> m_People;      // Danh sach nhan vien & khach hang (da hinh)
    CMyArray<CMovie*> m_Movies;       // Danh sach phim 2D & 3D (da hinh)
    CMyArray<CRoom> m_Rooms;          // Danh sach phong chieu mau
    CMyArray<CShowtime> m_Showtimes;  // Danh sach suat chieu
    CMyArray<CTicket*> m_Tickets;     // Danh sach ve da ban (da hinh)

    // Khong cho phep sao chep truc tiep quan ly rap de tranh loi double-free con tro
    CCinemaManager(const CCinemaManager&) = delete;
    CCinemaManager& operator=(const CCinemaManager&) = delete;

public:
    CCinemaManager();
    ~CCinemaManager();

    // 1. Them doi tuong vao he thong
    void AddPerson(CPerson* pPerson);
    void AddMovie(CMovie* pMovie);
    void AddRoom(const CRoom& room);
    void AddShowtime(const CShowtime& showtime);

    // 2. Tim kiem theo ma / so dien thoai
    CCustomer* FindCustomerByPhone(const CMyString& phone) const;
    CMovie* FindMovieById(const CMyString& movieId) const;
    CRoom* FindRoomById(const CMyString& roomId);
    CShowtime* FindShowtimeById(const CMyString& showtimeId);

    // 3. Nghiep vu Dat ve & Huy ve
    CTicket* BookTicket(const CMyString& ticketId, const CMyString& customerPhone,
        const CMyString& showtimeId, const CMyString& seatCode,
        const CMyString& ticketType, const CMyString& extraInfo = "");
    void CancelTicket(const CMyString& ticketId);

    // 4. Hien thi, Sap xep & Thong ke doanh thu
    void PrintAllMovies() const;
    void PrintAllCustomers() const;
    void PrintAllShowtimes() const;
    void PrintAllTickets() const;
    void SortMoviesByTitle();
    double CalculateTotalRevenue() const;

    // 5. Luu & Doc du lieu ra file van ban
    void SaveTicketsToFile(const CMyString& fileName) const;
    void SaveMoviesToFile(const CMyString& fileName) const;
};