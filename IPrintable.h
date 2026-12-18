#pragma once
#include "CMyArray.h"
#include "CMyMatrix.h"
#include "CMyString.h"
#include <iostream>
using namespace std;
class IPrintable {
public:
    virtual ~IPrintable() {}
    virtual void PrintInfo() const = 0;
};