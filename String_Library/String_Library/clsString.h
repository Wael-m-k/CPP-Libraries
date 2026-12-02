#pragma once

#include <iostream>
#include <vector>
#include <string>
using namespace std;

class clsString
{

private:
    string _Value;

public:

    clsString()
    {

        _Value = "";
    }

    clsString(string Value)
    {

        _Value = Value;
    }


    void SetValue(string Value) {
        _Value = Value;
    }

    string GetValue() {
        return _Value;
    }

    __declspec(property(get = GetValue, put = SetValue)) string Value;

    static short CountWords(string S1)
    {

        string delim = " "; 
        short Counter = 0;
        short pos = 0;
        string sWord; 


        while ((pos = S1.find(delim)) != std::string::npos)
        {
            sWord = S1.substr(0, pos);
            if (sWord != "")
            {
                Counter++;
            }

            
            S1.erase(0, pos + delim.length());
        }

        if (S1 != "")
        {
            Counter++;
        }

        return Counter;

    }

    short CountWords()
    {
        return CountWords(_Value);
    };

    static void PrintFirstLetterOfEachWord(string S1)
    {
        bool isFirstLetter = true;
        for (int i = 0; i < S1.length(); i++)
        {
            if (S1[i] != ' ' && isFirstLetter)
                cout << S1[i] << endl;
            isFirstLetter = (S1[i] == ' ' ? true : false);
        }
    }

    void PrintFirstLetterOfEachWord()
    {

        PrintFirstLetterOfEachWord(_Value);
    }

    static string UpperFirstLetterOfEachWord(string S1)
    {
        bool isFirstLetter = true;
        for (short i = 0; i < S1.length(); i++)
        {
            if (S1[i] != ' ' && isFirstLetter)
            {
                S1[i] = toupper(S1[i]);
            }
            isFirstLetter = (S1[i] == ' ' ? true : false);
        }
        return S1;
    }

    void UpperFirstLetterOfEachWord()
    {
        _Value = UpperFirstLetterOfEachWord(_Value);
    }

    static string LowerFirstLetterOfEachWord(string S1)
    {
        bool isFirstLetter = true;
        for (short i = 0; i < S1.length(); i++)
        {
            if (S1[i] != ' ' && isFirstLetter)
            {
                S1[i] = tolower(S1[i]);
            }
            isFirstLetter = (S1[i] == ' ' ? true : false);
        }
        return S1;
    }

    void LowerFirstLetterOfEachWord()
    {
        _Value = LowerFirstLetterOfEachWord(_Value);
    }

    enum enWhatToCount { SmallLetters = 0, CapitalLetters = 1, All = 3 };

    static short CountLetters(string S1, enWhatToCount WhatToCount = enWhatToCount::All)
    {
        if (WhatToCount == enWhatToCount::All)
        {
            return S1.length();
        }

        short Counter = 0;

        for (short i = 0; i < S1.length(); i++)
        {
            if (WhatToCount == enWhatToCount::CapitalLetters && isupper(S1[i]))
                Counter++;
            if (WhatToCount == enWhatToCount::SmallLetters && islower(S1[i]))
                Counter++;
        }
        return Counter;
    }

    short CountLetters(enWhatToCount WhatToCount = enWhatToCount::All)
    {
        return CountLetters(_Value,WhatToCount);
    }

   static short CountChar(string st, char Letter)
    {
        int counter = 0;
        for (int i = 0; i < st.length(); i++)
        {
            if (st[i] == Letter)
                counter++;


        }
        return  counter;
    }

   short CountChar( char Letter)
   {
       return CountChar(_Value, Letter);
   }

   static char InvertCharacter(char c)
   {
       return isupper(c) ? tolower(c) : toupper(c);
   }

   static bool IsVowel(char Ch1)
   {
       Ch1 = tolower(Ch1);

       return ((Ch1 == 'a') || (Ch1 == 'e') || (Ch1 == 'i') || (Ch1 == 'o') || (Ch1 == 'u'));
   }

   static short CountVowels(string S1)
   {
       short Counter = 0;

       for (short i = 0; i < S1.length(); i++)
       {
           if (IsVowel(S1[i]))
               Counter++;
       }

       return Counter;
   }

   short CountVowels()
   {
       return CountVowels(_Value);
   }

   static void PrintAllVowels(string S1)
   {
       for (short i = 0; i < S1.length(); i++)
       {
           if (IsVowel(S1[i]))
               cout << S1[i] << "\t";
       }
   }

   void PrintAllVowels()
   {
       PrintAllVowels(_Value);
   }


   static vector<string> SplitString(string S1, string delim)
   {
       size_t pos = 0;
       string sWord;
       vector<string> vContainer;

       while ((pos = S1.find(delim)) != std::string::npos)
       {
           sWord = S1.substr(0, pos);
           if (sWord != "")
           {
               vContainer.push_back(sWord);
           }
           S1.erase(0, pos + delim.length());
       } 

       if (S1 != "")
       {
           vContainer.push_back(S1);
       }

       return vContainer;
   }
   
   vector <string> SplitString( string delim)
   {
       return SplitString(_Value, delim);
   }

   static string TrimLeft(string S1)
   {
       for (short i = 0; i < S1.length(); i++)
       {
           if (S1[i] != ' ')
           {
               return S1.substr(i, S1.length() - i);
           }
       }
       return "";
   }

   void TrimLeft()
   {
       _Value = TrimLeft(_Value);
   }

   static string TrimRight(string S1)
   {
       for (short i = S1.length() - 1; i >= 0; i--)
       {
           if (S1[i] != ' ')
           {
               return S1.substr(0, i + 1);
           }
       }
       return "";
   }

   void TrimRight()
   {
       _Value = TrimRight(_Value);
   }

   static string Trim(string S1)
   {
       return (TrimLeft(TrimRight(S1)));
   }

   void Trim()
   {
       _Value = Trim(_Value);
   }

   static string JoinString(vector<string> vString, string Delim)
   {
       if (vString.empty())
           return "";

       string S1 = "";

       for (string& s : vString)
       {
           S1 = S1 + s + Delim;
       }

       return S1.substr(0, S1.length() - Delim.length());
   }

   static string ReverseWordsInString(string S1)
   {
       vector<string> vString;
       string S2 = "";

       vString = SplitString(S1, " ");

       vector<string>::iterator iter = vString.end();

       while (iter != vString.begin())
       {
           --iter;
           S2 += *iter + " ";
       }

       if (!S2.empty())
           S2 = S2.substr(0, S2.length() - 1);  

       return S2;
   }

   void ReverseWordsInString()
   {
       _Value = ReverseWordsInString(_Value);
   }

   static string ReplaceWord(string S1, string StringToReplace, string sReplaceTo)
   {
       size_t pos = S1.find(StringToReplace);

       while (pos != std::string::npos)
       {
           S1 = S1.replace(pos, StringToReplace.length(), sReplaceTo);
           pos = S1.find(StringToReplace);
       }

       return S1;
   }

   void ReplaceWord(string StringToReplace, string sReplaceTo)
   {
       _Value = ReplaceWord(_Value, StringToReplace, sReplaceTo);
   }

   static string RemovePunctuations(string S1)
   {
       string S2 = "";

       for (short i = 0; i < S1.length(); i++)
       {
           if (!ispunct(S1[i]))
           {
               S2 += S1[i];
           }
       }

       return S2;
   }

   void RemovePunctuations()
   {
       _Value = RemovePunctuations(_Value);
   }



  
   


};
