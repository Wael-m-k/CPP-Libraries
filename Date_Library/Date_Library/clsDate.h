#pragma warning(disable : 4996)
#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include "clsString.h"

using namespace std;
class clsDate
{


    
private:    
        short _Day = 0;
        short _Month = 0;
        short _Year = 0;
  
public:

    clsDate(short Day, short Month, short Year)
    {
        _Day = Day;
        _Month = Month;
        _Year = Year;
    }
    clsDate()
    {
        *this = GetSystemDate();
    }

    clsDate(string sDate)
    {
        *this = StringToDate(sDate);
    }

    clsDate(short DateOrderInYear, short Year)
    {
        *this = GetDateFromDayOrderInYear(DateOrderInYear, Year);
    }



    void SetDay(short Day) {
        _Day = Day;
    }

    short GetDay() {
        return _Day;
    }
    __declspec(property(get = GetDay, put = SetDay)) short Day;

    // Month
    void SetMonth(short Month) {
        _Month = Month;
    }

    short GetMonth() {
        return _Month;
    }
    __declspec(property(get = GetMonth, put = SetMonth)) short Month;

    // Year
    void SetYear(short Year) {
        _Year = Year;
    }

    short GetYear() {
        return _Year;
    }
    __declspec(property(get = GetYear, put = SetYear)) short Year;

    enum enDateCompare { Before = -1, Equal = 0, After = 1 };

    void Print()
    {
        cout << DateToString() << endl;
    }

    // ==========================================
    // 1. Basic Date & Calendar Helper Functions
    // ==========================================

    static bool IsLeapYear(short year)
    {
        return (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0));
    }

    bool IsLeapYear()
    {
        return IsLeapYear(_Year);
    }


    static short GetTotalDaysInYear(short year)
    {
        return IsLeapYear(year) ? 366 : 365;
    }

    short GetTotalDaysInYear()
    {
        return GetTotalDaysInYear(_Year);
    }

    static int GetTotalHoursInYear(short year)
    {
        return GetTotalDaysInYear(year) * 24;
    }

    int GetTotalHoursInYear()
    {
        return GetTotalHoursInYear(_Year);
    }

    static long GetTotalMinutesInYear(short year)
    {
        return GetTotalHoursInYear(year) * 60;
    }

    long GetTotalMinutesInYear()
    {
        return GetTotalMinutesInYear(_Year);
    }

    static long long GetTotalSecondsInYear(short year)
    {
        return (long long)GetTotalMinutesInYear(year) * 60;
    }

    long long GetTotalSecondsInYear()
    {
        return GetTotalSecondsInYear(_Year);
    }

    static short GetTotalDaysInMonth(short year, short month)
    {
        if (month < 1 || month > 12)
            return 0;

        short DaysInMonths[13] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
        return (month == 2 && IsLeapYear(year)) ? 29 : DaysInMonths[month];
    }

    short GetTotalDaysInMonth()
    {
        return GetTotalDaysInMonth(_Year, _Month);
    }

    static int GetTotalHoursInMonth(short year, short month)
    {
        return GetTotalDaysInMonth(year, month) * 24;
    }

    int GetTotalHoursInMonth()
    {
        return GetTotalHoursInMonth(_Year, _Month);
    }

    static int GetTotalMinutesInMonth(short year, short month)
    {
        return GetTotalHoursInMonth(year, month) * 60;
    }

    int GetTotalMinutesInMonth()
    {
        return GetTotalMinutesInMonth(_Year, _Month);
    }

    static int GetTotalSecondsInMonth(short year, short month)
    {
        return GetTotalMinutesInMonth(year, month) * 60;
    }

    int GetTotalSecondsInMonth()
    {
        return GetTotalSecondsInMonth(_Year, _Month);
    }

    static short GetDayOfWeekOrder(short year, short month, short day = 1)
    {
        short a = (14 - month) / 12;
        short y = year - a;
        short m = month + (12 * a) - 2;
        return (day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
    }

    short GetDayOfWeekOrder()
    {
        return GetDayOfWeekOrder(*this);
    }
   
    static short GetDayOfWeekOrder(clsDate Date)
    {
        return GetDayOfWeekOrder(Date.Year, Date.Month, Date.Day);
    }

    static string GetWeekDayName(short DayOfWeekOrder)
    {
        string arrWeekDaysName[7] = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" };
        return arrWeekDaysName[DayOfWeekOrder];
    }

  
    string GetWeekDayName()
    {
        return GetWeekDayName(GetDayOfWeekOrder());
    }

    static string GetMonthShortName(short Month)
    {
        if (Month < 1 || Month > 12)
            return "";

        string Months[13] = { "", "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };
        return Months[Month];
    }

    string GetMonthShortName()
    {
        return GetMonthShortName(_Month);
    }

    static void PrintMonthCalendar(short Year, short Month)
    {
        short NumberOfDays = GetTotalDaysInMonth(Year, Month);
        short Current = GetDayOfWeekOrder(Year, Month, 1);

        printf("\n  _______________%s_______________\n\n", GetMonthShortName(Month).c_str());
        printf("  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");

        short i;
        for (i = 0; i < Current; i++)
            printf("     ");

        for (short j = 1; j <= NumberOfDays; j++)
        {
            printf("%5d", j);

            if (++i == 7)
            {
                i = 0;
                printf("\n");
            }
        }

        printf("\n  _________________________________\n");
    }

    void PrintMonthCalendar()
    {
        PrintMonthCalendar(_Year, _Month);
    }
    static void PrintYearCalendar(short Year)
    {
        printf("\n  ---------------------------------\n");
        printf("           Calendar - %d           \n", Year);
        printf("  ---------------------------------\n");

        for (short i = 1; i <= 12; i++)
        {
            PrintMonthCalendar(Year, i);
        }
    }

    void PrintYearCalendar()
    {
        PrintYearCalendar(_Year);
    }

    // ==========================================
    // 2. Day Order & Date Conversion Functions
    // ==========================================

    static short GetNumberOfDaysFromTheBeginingOfTheYear(short year, short month, short day)
    {
        short TotalDays = 0;
        for (short i = 1; i < month; i++)
        {
            TotalDays += GetTotalDaysInMonth(year, i);
        }
        return TotalDays + day;
    }

    short GetNumberOfDaysFromTheBeginingOfTheYear()
    {
        return GetNumberOfDaysFromTheBeginingOfTheYear(_Year, _Month, _Day);
    }

    static clsDate GetDateFromDayOrderInYear(short DayOrderInYear, short year)
    {
        if (DayOrderInYear < 1)
            return clsDate(0, 0, year);

        short DaysInCurrentMonth = 0;
        for (short Month = 1; Month <= 12; Month++)
        {
            DaysInCurrentMonth = GetTotalDaysInMonth(year, Month);

            if (DayOrderInYear <= DaysInCurrentMonth)
            {
                return clsDate(DayOrderInYear, Month, year);
            }

            DayOrderInYear -= DaysInCurrentMonth;
        }

        return clsDate(0, 0, year);
    }
    // ==========================================
    // 3. System Date & Validation Checkers
    // ==========================================

    static clsDate GetSystemDate()
    {
        time_t t = time(0);
        tm* now = localtime(&t);

        short Day, Month, Year;
        Year = now->tm_year + 1900;
        Month = now->tm_mon + 1;
        Day = now->tm_mday;

        return clsDate(Day, Month, Year);
    }
    static bool IsValidDate(clsDate Date)
    {
        if (Date.Month < 1 || Date.Month > 12)
            return false;

        short DaysInMonth = GetTotalDaysInMonth(Date.Year, Date.Month);
        if (Date.Day < 1 || Date.Day > DaysInMonth)
            return false;

        return true;
    }

    bool IsValidDate()
    {
        return IsValidDate(*this);
    }

    static bool IsLastDayInMonth(clsDate Date)
    {
        return (Date.Day == GetTotalDaysInMonth(Date.Year, Date.Month));
    }

    bool IsLastDayInMonth()
    {
        return IsLastDayInMonth(*this);
    }

    static bool IsLastMonthInYear(short Month)
    {
        return (Month == 12);
    }

    bool IsLastMonthInYear()
    {
        return IsLastMonthInYear(_Month);
    }

    // ==========================================
    // 4. Date Comparison Functions
    // ==========================================

    static bool IsDate1BeforeDate2(clsDate Date1, clsDate Date2)
    {
        return (Date1.Year < Date2.Year) ? true :
            (Date1.Year == Date2.Year) ? ((Date1.Month < Date2.Month) ? true :
                (Date1.Month == Date2.Month) ? (Date1.Day < Date2.Day) : false)
            : false;
    }

    bool IsDateBeforeDate2(clsDate Date)
    {
        return IsDate1BeforeDate2(*this, Date);
    }

    static bool IsDate1EqualDate2(clsDate Date1, clsDate Date2)
    {
        return ((Date1.Year == Date2.Year) && (Date1.Month == Date2.Month) && (Date1.Day == Date2.Day));
    }

    bool IsDateEqualDate2(clsDate Date2)
    {
        return IsDate1EqualDate2(*this, Date2);
    }

    static bool IsDate1AfterDate2(clsDate Date1, clsDate Date2)
    {
        return (!IsDate1BeforeDate2(Date1, Date2) && !IsDate1EqualDate2(Date1, Date2));
    }

    bool IsDateAfterDate2(clsDate Date2)
    {
        return IsDate1AfterDate2(*this, Date2);
    }

    static enDateCompare CompareDates(clsDate Date1, clsDate Date2)
    {
        if (IsDate1BeforeDate2(Date1, Date2))
            return enDateCompare::Before;

        if (IsDate1EqualDate2(Date1, Date2))
            return enDateCompare::Equal;

        return enDateCompare::After;
    }

    enDateCompare CompareDates(clsDate Date2)
    {
        return CompareDates(*this, Date2);
    }

    // ==========================================
    // 5. Date Increment / Addition Operations
    // ==========================================

    static clsDate IncreaseDateByOneDay(clsDate Date)
    {
        if (IsLastDayInMonth(Date))
        {
            Date.Day = 1;
            if (IsLastMonthInYear(Date.Month))
            {
                Date.Month = 1;
                Date.Year++;
            }
            else
            {
                Date.Month++;
            }
        }
        else
        {
            Date.Day++;
        }
        return Date;
    }

    void IncreaseDateByOneDay()
    {
        *this = IncreaseDateByOneDay(*this);
    }

    static clsDate IncreaseDateByXDays(clsDate Date, short DaysToAdd)
    {
        for (short i = 1; i <= DaysToAdd; i++)
        {
            Date = IncreaseDateByOneDay(Date);
        }
        return Date;
    }

    void IncreaseDateByXDays(short DaysToAdd)
    {
        *this = IncreaseDateByXDays(*this, DaysToAdd);
    }

    static clsDate IncreaseDateByOneWeek(clsDate Date)
    {
        return IncreaseDateByXDays(Date, 7);
    }

    void IncreaseDateByOneWeek()
    {
        *this = IncreaseDateByOneWeek(*this);
    }

    static clsDate IncreaseDateByXWeeks(clsDate Date, short WeeksToAdd)
    {
        for (short i = 1; i <= WeeksToAdd; i++)
        {
            Date = IncreaseDateByOneWeek(Date);
        }
        return Date;
    }

    void IncreaseDateByXWeeks(short WeeksToAdd)
    {
        *this = IncreaseDateByXWeeks(*this, WeeksToAdd);
    }

    static clsDate IncreaseDateByOneMonth(clsDate Date)
    {
        if (Date.Month == 12)
        {
            Date.Month = 1;
            Date.Year++;
        }
        else
        {
            Date.Month++;
        }

        short NumberOfDaysInCurrentMonth = GetTotalDaysInMonth(Date.Year, Date.Month);
        if (Date.Day > NumberOfDaysInCurrentMonth)
        {
            Date.Day = NumberOfDaysInCurrentMonth;
        }
        return Date;
    }

    void IncreaseDateByOneMonth()
    {
        *this = IncreaseDateByOneMonth(*this);
    }

    static clsDate IncreaseDateByXMonths(clsDate Date, short MonthsToAdd)
    {
        for (short i = 1; i <= MonthsToAdd; i++)
        {
            Date = IncreaseDateByOneMonth(Date);
        }
        return Date;
    }

    void IncreaseDateByXMonths(short MonthsToAdd)
    {
        *this = IncreaseDateByXMonths(*this, MonthsToAdd);
    }

    static clsDate IncreaseDateByXYears(clsDate Date, short YearsToAdd)
    {
        Date.Year += YearsToAdd;
        short NumberOfDaysInCurrentMonth = GetTotalDaysInMonth(Date.Year, Date.Month);
        if (Date.Day > NumberOfDaysInCurrentMonth)
        {
            Date.Day = NumberOfDaysInCurrentMonth;
        }
        return Date;
    }

    void IncreaseDateByXYears(short YearsToAdd)
    {
        *this = IncreaseDateByXYears(*this, YearsToAdd);
    }

    static clsDate IncreaseDateByOneYear(clsDate Date)
    {
        return IncreaseDateByXYears(Date, 1);
    }

    void IncreaseDateByOneYear()
    {
        *this = IncreaseDateByOneYear(*this);
    }

    static clsDate IncreaseDateByOneDecade(clsDate Date)
    {
        return IncreaseDateByXYears(Date, 10);
    }

    void IncreaseDateByOneDecade()
    {
        *this = IncreaseDateByOneDecade(*this);
    }

    static clsDate IncreaseDateByXDecades(clsDate Date, short DecadesToAdd)
    {
        return IncreaseDateByXYears(Date, DecadesToAdd * 10);
    }

    void IncreaseDateByXDecades(short DecadesToAdd)
    {
        *this = IncreaseDateByXDecades(*this, DecadesToAdd);
    }

    static clsDate IncreaseDateByOneCentury(clsDate Date)
    {
        return IncreaseDateByXYears(Date, 100);
    }

    void IncreaseDateByOneCentury()
    {
        *this = IncreaseDateByOneCentury(*this);
    }

    static clsDate IncreaseDateByXCenturies(clsDate Date, short CenturiesToAdd)
    {
        return IncreaseDateByXYears(Date, CenturiesToAdd * 100);
    }

    void IncreaseDateByXCenturies(short CenturiesToAdd)
    {
        *this = IncreaseDateByXCenturies(*this, CenturiesToAdd);
    }

    static clsDate IncreaseDateByOneMillennium(clsDate Date)
    {
        return IncreaseDateByXYears(Date, 1000);
    }

    void IncreaseDateByOneMillennium()
    {
        *this = IncreaseDateByOneMillennium(*this);
    }

    // ==========================================
    // 6. Date Decrement / Subtraction Operations
    // ==========================================

    static clsDate DecreaseDateByOneDay(clsDate Date)
    {
        if (Date.Day == 1)
        {
            if (Date.Month == 1)
            {
                Date.Month = 12;
                Date.Year--;
            }
            else
            {
                Date.Month--;
            }
            Date.Day = GetTotalDaysInMonth(Date.Year, Date.Month);
        }
        else
        {
            Date.Day--;
        }
        return Date;
    }

    void DecreaseDateByOneDay()
    {
        *this = DecreaseDateByOneDay(*this);
    }

    static clsDate DecreaseDateByXDays(clsDate Date, short DaysToRemove)
    {
        for (short i = 1; i <= DaysToRemove; i++)
        {
            Date = DecreaseDateByOneDay(Date);
        }
        return Date;
    }

    void DecreaseDateByXDays(short DaysToRemove)
    {
        *this = DecreaseDateByXDays(*this, DaysToRemove);
    }

    static clsDate DecreaseDateByOneWeek(clsDate Date)
    {
        return DecreaseDateByXDays(Date, 7);
    }

    void DecreaseDateByOneWeek()
    {
        *this = DecreaseDateByOneWeek(*this);
    }

    static clsDate DecreaseDateByXWeeks(clsDate Date, short WeeksToRemove)
    {
        for (short i = 1; i <= WeeksToRemove; i++)
        {
            Date = DecreaseDateByOneWeek(Date);
        }
        return Date;
    }

    void DecreaseDateByXWeeks(short WeeksToRemove)
    {
        *this = DecreaseDateByXWeeks(*this, WeeksToRemove);
    }

    static clsDate DecreaseDateByOneMonth(clsDate Date)
    {
        if (Date.Month == 1)
        {
            Date.Month = 12;
            Date.Year--;
        }
        else
        {
            Date.Month--;
        }

        short NumberOfDaysInCurrentMonth = GetTotalDaysInMonth(Date.Year, Date.Month);
        if (Date.Day > NumberOfDaysInCurrentMonth)
        {
            Date.Day = NumberOfDaysInCurrentMonth;
        }
        return Date;
    }

    void DecreaseDateByOneMonth()
    {
        *this = DecreaseDateByOneMonth(*this);
    }

    static clsDate DecreaseDateByXMonths(clsDate Date, short MonthsToRemove)
    {
        for (short i = 1; i <= MonthsToRemove; i++)
        {
            Date = DecreaseDateByOneMonth(Date);
        }
        return Date;
    }

    void DecreaseDateByXMonths(short MonthsToRemove)
    {
        *this = DecreaseDateByXMonths(*this, MonthsToRemove);
    }

    static clsDate DecreaseDateByXYears(clsDate Date, short YearsToRemove)
    {
        Date.Year -= YearsToRemove;
        short NumberOfDaysInCurrentMonth = GetTotalDaysInMonth(Date.Year, Date.Month);
        if (Date.Day > NumberOfDaysInCurrentMonth)
        {
            Date.Day = NumberOfDaysInCurrentMonth;
        }
        return Date;
    }

    void DecreaseDateByXYears(short YearsToRemove)
    {
        *this = DecreaseDateByXYears(*this, YearsToRemove);
    }

    static clsDate DecreaseDateByOneYear(clsDate Date)
    {
        return DecreaseDateByXYears(Date, 1);
    }

    void DecreaseDateByOneYear()
    {
        *this = DecreaseDateByOneYear(*this);
    }

    static clsDate DecreaseDateByOneDecade(clsDate Date)
    {
        return DecreaseDateByXYears(Date, 10);
    }

    void DecreaseDateByOneDecade()
    {
        *this = DecreaseDateByOneDecade(*this);
    }

    static clsDate DecreaseDateByXDecades(clsDate Date, short DecadesToRemove)
    {
        return DecreaseDateByXYears(Date, DecadesToRemove * 10);
    }

    void DecreaseDateByXDecades(short DecadesToRemove)
    {
        *this = DecreaseDateByXDecades(*this, DecadesToRemove);
    }

    static clsDate DecreaseDateByOneCentury(clsDate Date)
    {
        return DecreaseDateByXYears(Date, 100);
    }

    void DecreaseDateByOneCentury()
    {
        *this = DecreaseDateByOneCentury(*this);
    }

    static clsDate DecreaseDateByXCenturies(clsDate Date, short CenturiesToRemove)
    {
        return DecreaseDateByXYears(Date, CenturiesToRemove * 100);
    }

    void DecreaseDateByXCenturies(short CenturiesToRemove)
    {
        *this = DecreaseDateByXCenturies(*this, CenturiesToRemove);
    }

    static clsDate DecreaseDateByOneMillennium(clsDate Date)
    {
        return DecreaseDateByXYears(Date, 1000);
    }

    void DecreaseDateByOneMillennium()
    {
        *this = DecreaseDateByOneMillennium(*this);
    }

    // ==========================================
    // 7. Workdays & Vacation Calculations
    // ==========================================

    static bool IsEndOfWeek(clsDate Date)
    {
        return GetDayOfWeekOrder(Date) == 6;
    }

    bool IsEndOfWeek()
    {
        return IsEndOfWeek(*this);
    }

    static bool IsWeekEnd(clsDate Date)
    {
        short DayOfWeekOrder = GetDayOfWeekOrder(Date);
        return (DayOfWeekOrder == 5 || DayOfWeekOrder == 6);
    }

    bool IsWeekEnd()
    {
        return IsWeekEnd(*this);
    }

    static bool IsBusinessDay(clsDate Date)
    {
        return !IsWeekEnd(Date);
    }

    bool IsBusinessDay()
    {
        return IsBusinessDay(*this);
    }

    static short GetDaysUntilEndOfWeek(clsDate Date)
    {
        return 6 - GetDayOfWeekOrder(Date);
    }

    short GetDaysUntilEndOfWeek()
    {
        return GetDaysUntilEndOfWeek(*this);
    }

    static void SwapTwoDates(clsDate& Date1, clsDate& Date2)
    {
        clsDate Temp = Date1;
        Date1 = Date2;
        Date2 = Temp;
    }

    static int GetDiffInDaysBetweenTwoDates(clsDate Date1, clsDate Date2, bool IncludeEndDay = false)
    {
        short SwapFlagValue = 1;
        if (IsDate1AfterDate2(Date1, Date2))
        {
            SwapTwoDates(Date1, Date2);
            SwapFlagValue = -1;
        }

        int DaysDiff = 0;
        while (IsDate1BeforeDate2(Date1, Date2))
        {
            DaysDiff++;
            Date1 = IncreaseDateByOneDay(Date1);
        }

        return IncludeEndDay ? (DaysDiff + 1) * SwapFlagValue : DaysDiff * SwapFlagValue;
    }

    int GetDiffInDaysBetweenTwoDates(clsDate Date2, bool IncludeEndDay = false)
    {
        return GetDiffInDaysBetweenTwoDates(*this, Date2, IncludeEndDay);
    }

    static short GetDaysUntilEndOfMonth(clsDate Date)
    {
        clsDate EndOfMonthDate = Date;
        EndOfMonthDate.Day = GetTotalDaysInMonth(Date.Year, Date.Month);
        return GetDiffInDaysBetweenTwoDates(Date, EndOfMonthDate, true);
    }

    short GetDaysUntilEndOfMonth()
    {
        return GetDaysUntilEndOfMonth(*this);
    }

    static short GetDaysUntilEndOfYear(clsDate Date)
    {
        clsDate EndOfYearDate(31, 12, Date.Year);
        return GetDiffInDaysBetweenTwoDates(Date, EndOfYearDate, true);
    }

    short GetDaysUntilEndOfYear()
    {
        return GetDaysUntilEndOfYear(*this);
    }

    static short GetVacationDays(clsDate VacationStart, clsDate VacationEnd)
    {
        short Counter = 0;
        while (IsDate1BeforeDate2(VacationStart, VacationEnd))
        {
            if (IsBusinessDay(VacationStart))
            {
                Counter++;
            }
            VacationStart = IncreaseDateByOneDay(VacationStart);
        }
        return Counter;
    }

    static clsDate CalculateVacationReturnDate(clsDate VacationStart, short VacationDays)
    {
        short WeekEndCounter = 0;
        while (IsWeekEnd(VacationStart))
        {
            VacationStart = IncreaseDateByOneDay(VacationStart);
        }

        for (short i = 1; i <= VacationDays + WeekEndCounter; i++)
        {
            if (IsWeekEnd(VacationStart))
                WeekEndCounter++;

            VacationStart = IncreaseDateByOneDay(VacationStart);
        }

        while (IsWeekEnd(VacationStart))
        {
            VacationStart = IncreaseDateByOneDay(VacationStart);
        }

        return VacationStart;
    }

    // ==========================================
    // 8. Date Periods & Overlap Operations
    // ==========================================

   /*struct stPeriod
    {
        clsDate StartDate;
        clsDate EndDate;
    };

    bool IsOverlapPeriods(stPeriod Period1, stPeriod Period2)
    {
        if (CompareDates(Period2.EndDate, Period1.StartDate) == enDateCompare::Before ||
            CompareDates(Period2.StartDate, Period1.EndDate) == enDateCompare::After)
            return false;
        else
            return true;
    }

    int GetPeriodLengthInDays(stPeriod Period, bool IncludeEndDate = false)
    {
        return GetDiffInDaysBetWeenTwoDates(Period.StartDate, Period.EndDate, IncludeEndDate);
    }

    bool IsDateInPeriod(stPeriod Period, clsDate Date)
    {
        return !(CompareDates(Date, Period.StartDate) == enDateCompare::Before ||
            CompareDates(Date, Period.EndDate) == enDateCompare::After);
    }

    int CountOverlapDays(stPeriod Period1, stPeriod Period2)
    {
        int Period1Length = GetPeriodLengthInDays(Period1, true);
        int Period2Length = GetPeriodLengthInDays(Period2, true);
        int OverlapDays = 0;

        if (!IsOverlapPeriods(Period1, Period2))
            return 0;

        if (Period1Length < Period2Length)
        {
            while (IsDate1BeforeDate2(Period1.StartDate, Period1.EndDate))
            {
                if (IsDateInPeriod(Period2, Period1.StartDate))
                    OverlapDays++;

                Period1.StartDate = IncreaseDateByOneDay(Period1.StartDate);
            }
            if (IsDateInPeriod(Period2, Period1.EndDate))
                OverlapDays++;
        }
        else
        {
            while (IsDate1BeforeDate2(Period2.StartDate, Period2.EndDate))
            {
                if (IsDateInPeriod(Period1, Period2.StartDate))
                    OverlapDays++;

                Period2.StartDate = IncreaseDateByOneDay(Period2.StartDate);
            }
            if (IsDateInPeriod(Period1, Period2.EndDate))
                OverlapDays++;
        }

        return OverlapDays;
    }*/

    // ==========================================
    // 9. String Formatting & Parsing Operations
    // ==========================================

    static clsDate StringToDate(string DateString)
    {
        vector<string> vDate = clsString::Split(DateString, "/");
        return clsDate(stoi(vDate[0]), stoi(vDate[1]), stoi(vDate[2]));
    }

    static string DateToString(clsDate Date)
    {
        return to_string(Date.Day) + "/" + to_string(Date.Month) + "/" + to_string(Date.Year);
    }

    string DateToString()
    {
        return DateToString(*this);
    }

    static string FormatDate(clsDate Date, string DateFormat = "dd/mm/yyyy")
    {
        string FormattedDateString = "";
        FormattedDateString = clsString::ReplaceWord(DateFormat, "dd", to_string(Date.Day));
        FormattedDateString = clsString::ReplaceWord(FormattedDateString, "mm", to_string(Date.Month));
        FormattedDateString = clsString::ReplaceWord(FormattedDateString, "yyyy", to_string(Date.Year));
        return FormattedDateString;
    }

    string FormatDate(string DateFormat = "dd/mm/yyyy")
    {
        return FormatDate(*this, DateFormat);
    }

    // ==========================================
    // 10. Number To Text Function
    // ==========================================

    static string NumberToText(long long Number)
    {
        if (Number == 0)
        {
            return "";
        }

        if (Number < 0)
        {
            return "Minus " + NumberToText(-Number);
        }

        if (Number >= 1 && Number <= 19)
        {
            static const string arr[] = { "", "One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight",
                "Nine", "Ten", "Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen", "Sixteen",
                "Seventeen", "Eighteen", "Nineteen" };

            return arr[Number] + " ";
        }

        if (Number >= 20 && Number <= 99)
        {
            static const string arr[] = { "", "", "Twenty", "Thirty", "Forty", "Fifty", "Sixty", "Seventy", "Eighty", "Ninety" };
            return arr[Number / 10] + " " + NumberToText(Number % 10);
        }

        if (Number >= 100 && Number <= 999)
        {
            return NumberToText(Number / 100) + "Hundred " + NumberToText(Number % 100);
        }

        if (Number >= 1000 && Number <= 999999)
        {
            return NumberToText(Number / 1000) + "Thousand " + NumberToText(Number % 1000);
        }

        if (Number >= 1000000 && Number <= 999999999)
        {
            return NumberToText(Number / 1000000) + "Million " + NumberToText(Number % 1000000);
        }

        if (Number >= 1000000000)
        {
            return NumberToText(Number / 1000000000) + "Billion " + NumberToText(Number % 1000000000);
        }

        return "";
    }

};

