#include <Windows.h>
#include <iostream>

using namespace std;

int main()
{
    HANDLE hFile;
    BOOL bFile;
    char chBuffer[] = "Program for write and read API";
    DWORD dwNoByteToWrite = strlen(chBuffer);
    DWORD dwNoByteWritten = 0;

    char chReadBuffer[100] = { 0 }; // Буфер для чтения
    DWORD dwNoByteToRead = dwNoByteToWrite;
    DWORD dwNoByteRead = 0;

    // 1. Создание/Открытие файла
    hFile = CreateFile(
        L"C:\\SP\\File.txt",
        GENERIC_READ | GENERIC_WRITE,
        FILE_SHARE_READ,
        NULL,
        CREATE_NEW,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if (hFile == INVALID_HANDLE_VALUE)
    {
        cout << "CreateFile Failed & Error No =" << GetLastError() << endl;
        system("PAUSE");
        return 0;
    }
    else {
        cout << "CreateFile Success" << endl;
    }

    // 2. Запись строки в файл
    bFile = WriteFile(
        hFile,
        chBuffer,
        dwNoByteToWrite,
        &dwNoByteWritten,
        NULL);

    if (bFile == FALSE)
    {
        cout << "WriteFile Failed & Error No = " << GetLastError() << endl;
    }
    else {
        cout << "WriteFile Success" << endl;
    }

    // Сброс указателя файла в начало перед чтением
    SetFilePointer(hFile, 0, NULL, FILE_BEGIN);

    // 3. Чтение из файла
    bFile = ReadFile(
        hFile,
        chReadBuffer,
        dwNoByteToRead,
        &dwNoByteRead,
        NULL);

    if (bFile == FALSE)
    {
        cout << "ReadFile Failed & Error No = " << GetLastError() << endl;
    }
    else {
        cout << "ReadFile Success" << endl;
        cout << "Read Data: " << chReadBuffer << endl; // Вывод прочитанной строки
    }

    CloseHandle(hFile);
    system("PAUSE");
    return 0;
}