#include <windows.h>
#include <vector>

DWORD CalculateFileCRC32(const wchar_t* filePath, bool& bSuccess)
{
    bSuccess = false;

    // 1. Открываем файл для чтения
    HANDLE hFile = ::CreateFile(filePath, GENERIC_READ, FILE_SHARE_READ, NULL,
        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE) return 0;

    // 2. Инициализируем таблицу CRC32 (полином IEEE 802.3)
    static DWORD crcTable[256];
    static bool tableInitialized = false;
    if (!tableInitialized) {
        for (int i = 0; i < 256; i++) {
            DWORD crc = i;
            for (int j = 0; j < 8; j++) {
                if (crc & 1) crc = (crc >> 1) ^ 0xEDB88320;
                else crc >>= 1;
            }
            crcTable[i] = crc;
        }
        tableInitialized = true;
    }

    // 3. Читаем файл блоками по 64 КБ
    DWORD crc = 0xFFFFFFFF;
    const DWORD bufferSize = 65536;
    std::vector<BYTE> buffer(bufferSize);
    DWORD bytesRead = 0;

    // Построчно накапливаем результат
    while (::ReadFile(hFile, buffer.data(), bufferSize, &bytesRead, NULL) && bytesRead > 0) {
        for (DWORD i = 0; i < bytesRead; i++) {
            crc = crcTable[(crc ^ buffer[i]) & 0xFF] ^ (crc >> 8);
        }
    }

    ::CloseHandle(hFile);
    bSuccess = true;

    return ~crc; // Инвертируем результат в конце
}