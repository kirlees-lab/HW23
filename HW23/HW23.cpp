#include <iostream>
using namespace std;

class MyString {
    char* str;
    int length;
public:
    MyString()
    {
        length = 80;
        str = new char[length + 1];
        str[0] = '\0';
    }

    MyString(int size)
    {
        length = size;
        str = new char[length + 1];
        str[0] = '\0';
    }

    MyString(const char* Str)
    {
        length = strlen(Str);
        str = new char[length + 1];
        strcpy_s(str, length + 1, Str);
    }

    void Input()
    {
        cout << "Enter string: ";
        cin.getline(str, length + 1);
    }

    void Print()
    {
        cout << str << endl;
    }

    void MyStrcpy(MyString& obj)
    {
        length = obj.length;
        str = new char[length + 1];
        strcpy_s(str, length + 1, obj.str);
    }

    bool MyStrStr(const char* substr)
    {
        int len = strlen(substr);
        for (int i = 0; str[i] != '\0'; i++)
        {
            int j = 0;

            while (substr[j] != '\0' && str[i + j] == substr[j]) j++;

            if (j == len)
                return true;
        }
    }

    int MyChr(char c)
    {
        for (size_t i = 0; str[i] != '\0'; i++)
        {
            if (str[i] == c)
            {
                return i;
            }
        }
        return -1;
    }

    int MyStrLen()
    {
        int len = 0;
        for (size_t i = 0; str[i] != '\0'; i++)
        {
            len++;
        }
        return len;
    }

    void MyStrCat(MyString& b)
    {
        char* temp = new char[length + b.length + 1];

        strcpy_s(temp, length + b.length + 1, str);
        strcat_s(temp, length + b.length + 1, b.str);

        delete[] str;

        str = temp;
        length += b.length;
    }

    void MyDelChr(char c)
    {
        for (size_t i = 0; str[i] != '\0'; i++)
        {
            if (str[i] == c)
            {
                for (size_t j = i; str[j] != '\0'; j++)
                {
                    str[j] = str[j + 1];
                }
                length--;
                return;
            }
        }
    }

    int MyStrCmp(MyString& b)
    {
        if (length > b.length)
        {
            return 1;
        }
        else if (length < b.length)
        {
            return -1;
        }
        else
        {
            return 0;
        }
    }

    ~MyString()
    {
        delete[] str;
    }

    char& operator[](int index)
    {
        return str[index];
    }

    void operator()()
    {
        cin.getline(str, length + 1);
    }

    MyString operator+(char c)
    {
        MyString temp(*this);

        char* newStr = new char[temp.length + 2];

        strcpy_s(newStr, temp.length + 2, temp.str);

        newStr[temp.length] = c;

        delete[] temp.str;
        temp.str = newStr;
        temp.length++;

        return temp;
    }

    MyString operator+(int n)
    {
        MyString temp(*this);

        char* newStr = new char[temp.length + n + 1];

        strcpy_s(newStr, temp.length + n + 1, temp.str);

        for (int i = temp.length; i < temp.length + n; i++)
            newStr[i] = '*';

        delete[] temp.str;

        temp.str = newStr;
        temp.length += n;

        return temp;
    }

    MyString operator++(int)
    {
        return *this + '*';
    }
};

int main()
{
    MyString s1, s2;

    cout << "Enter first string: ";
    s1.Input();

    cout << "Enter second string: ";
    s2.Input();

    cout << "\nFirst string: ";
    s1.Print();

    cout << "Second string: ";
    s2.Print();

    cout << "\nLength of first string: " << s1.MyStrLen() << endl;

    s1.MyStrCat(s2);
    cout << "\nAfter concatenation: ";
    s1.Print();

    s1[0] = '#';
    cout << "\nAfter changing first character: ";
    s1.Print();

    s1.MyDelChr('r');
    cout << "\nAfter deleting 'r': ";
    s1.Print();

    cout << "\nEnter new string: ";
    s1();

    cout << "New string: ";
    s1.Print();

}
