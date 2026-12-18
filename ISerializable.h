#pragma once
#include "CMyArray.h"
#include "CMyMatrix.h"
#include "CMyString.h"
#include<iostream>
using namespace std; 
class ISerializable {
public:
    virtual ~ISerializable() {}
    virtual CMyString ToFileString() const = 0;
    virtual void FromFileString(const CMyString& line) = 0;
};