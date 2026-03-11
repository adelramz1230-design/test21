#include <iostream>
#include <string>
using namespace std;


class USBDevice {
public:
    virtual ~USBDevice() = default;
};

class USBPrinter : public USBDevice {
public:
    virtual string print(const string& data, int quality) = 0;
};

class USBScanner : public USBDevice {
public:
    virtual string scan(int quality) = 0;
};


class OldLPTPrinter {
public:
    string printLPT(const string& data) {
        return "LPT принтер: " + data;
    }
};

class OldLPTScanner {
public:
    string scanLPT() {
        return "LPT сканер: документ отсканирован";
    }
};


class PrinterAdapter : public USBPrinter {
private:
    OldLPTPrinter* printer;

    string qualityToString(int q) {
        if (q >= 80) return "высокое";
        if (q >= 50) return "среднее";
        return "черновик";
    }

public:
    PrinterAdapter(OldLPTPrinter* p) : printer(p) {}

    string print(const string& data, int quality) override {
        string qStr = qualityToString(quality);
        return printer->printLPT(data + " [качество " + qStr + "] (USB адаптер)");
    }
};


class ScannerAdapter : public USBScanner, private OldLPTScanner {
private:
    string qualityToString(int q) {
        if (q >= 80) return "высокое разрешение";
        if (q >= 50) return "среднее разрешение";
        return "низкое разрешение";
    }

public:
    string scan(int quality) override {
        string result = scanLPT();
        string qStr = qualityToString(quality);
        return result + " [" + qStr + "] (USB адаптер)";
    }
};

int main() 
{
    setlocale(0, "ru");
    cout << "=== USB АДАПТЕР ===\n\n";

    // Старые устройства
    OldLPTPrinter oldPrinter;
    OldLPTScanner oldScanner;

    // Адаптеры
    PrinterAdapter printerAdapter(&oldPrinter);
    ScannerAdapter scannerAdapter;

    // USB интерфейсы
    USBPrinter* usbPrinter = &printerAdapter;
    USBScanner* usbScanner = &scannerAdapter;

   
    cout << "Печать с разным качеством:\n";
    cout << "1. " << usbPrinter->print("Отчет.pdf", 95) << "\n";
    cout << "2. " << usbPrinter->print("Черновик.txt", 45) << "\n";
    cout << "3. " << usbPrinter->print("Фото.jpg", 75) << "\n";

    cout << "\nСканирование с разным качеством:\n";
    cout << "1. " << usbScanner->scan(85) << "\n";
    cout << "2. " << usbScanner->scan(30) << "\n";
    cout << "3. " << usbScanner->scan(60) << "\n";

    return 0;
}