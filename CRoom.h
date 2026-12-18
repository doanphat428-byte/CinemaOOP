#pragma once
#include "CSeat.h"
#include "CMyMatrix.h"
#include "CMyString.h"
#include <iostream>
using namespace std;

class CRoom {
private:
    CMyString m_RoomId;
    CMyString m_RoomName;
    CMyMatrix<CSeat> m_SeatGrid;

public:
    CRoom();
    CRoom(const CMyString& roomId, const CMyString& roomName, int rows, int cols);
    ~CRoom();

    // Getters & Setters
    CMyString GetRoomId() const;
    CMyString GetRoomName() const;
    int GetRows() const;
    int GetCols() const;

    void SetRoomId(const CMyString& roomId);
    void SetRoomName(const CMyString& roomName);

    // Khoi tao ma tran ghe (tu dong danh ma A1, A2... va phan loai Standard/VIP/Couple)
    void InitSeats(int rows, int cols);

    // Tim kiem & Thao tac dat/huy ghe theo ma (vi du: "B4")
    CSeat* FindSeat(const CMyString& seatCode);
    const CSeat* FindSeat(const CMyString& seatCode) const;
    void BookSeat(const CMyString& seatCode);
    void CancelSeat(const CMyString& seatCode);
    int CountAvailableSeats() const;

    // Hien thi so do ghe 2D ra man hinh
    void PrintSeatMap() const;
};