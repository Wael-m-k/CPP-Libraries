#include <iostream>
#include "clsDate.h"
using namespace std;

int main()
{
	clsDate Date1;
	Date1.Print();
	clsDate Date2("31/12/2022");

	Date2.IncreaseDateByOneMonth();
	Date2.Print();
}

