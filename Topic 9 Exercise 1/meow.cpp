#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main()
{
    ifstream file;
    file.exceptions(ifstream::failbit);

    try
    {
        file.open("C:\\Users\\Nishat\\Desktop\\subdomain\\test.txt");

        file.exceptions(ifstream::badbit);

        string line;
        while (getline(file, line))
        {
            cout << line << endl;
        }
    }
    catch (const exception &e)
    {
        cout << "Error: Unable to open file!" << endl;
    }

    return 0;
}