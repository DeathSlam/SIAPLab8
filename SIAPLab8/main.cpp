#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <string>

using namespace std;


class Stroka
{
private:
    char* str;
    int capacity;

    static int  myLength(const char* s) { int n = 0; while (s[n]) n++; return n; }
    static void myCopy(char* d, const char* s) { int i = 0; while ((d[i] = s[i])) i++; }

public:
    Stroka() : capacity(1) { str = new char[1]; str[0] = '\0'; }
    Stroka(const char* s) { capacity = myLength(s) + 1; str = new char[capacity]; myCopy(str, s); }
    Stroka(const Stroka& s) { capacity = s.capacity; str = new char[capacity]; myCopy(str, s.str); }
    ~Stroka() { delete[] str; }

    Stroka& operator=(const Stroka& s)
    {
        if (this == &s) return *this;
        delete[] str;
        capacity = s.capacity;
        str = new char[capacity];
        myCopy(str, s.str);
        return *this;
    }

    int dlina() const { return myLength(str); }
    const char* c_str() const { return str; }

    void assignFromBuffer(const char* buf)
    {
        delete[] str;
        capacity = myLength(buf) + 1;
        str = new char[capacity];
        myCopy(str, buf);
    }

    friend ostream& operator<<(ostream& os, const Stroka& s)
    {
        os << s.str;
        return os;
    }

    friend istream& operator>>(istream& is, Stroka& s)
    {
        char buf[1024];
        is >> buf;                
        s.assignFromBuffer(buf);
        return is;
    }
};

void demoStrokaStreams()
{
    cout << "--- 1) Потоковый ввод/вывод объектов класса Stroka ---\n";
    Stroka a, b("Hello");
    cout << "Введите слово для объекта Stroka (через cin >>): ";
    cin >> a;
    cout << "a = " << a << ", b = " << b << endl;
    cout << "Запись через << в файл stroka_out.txt\n";
    ofstream fout("stroka_out.txt");
    fout << a << " " << b << endl;
    fout.close();

    Stroka c, d;
    ifstream fin("stroka_out.txt");
    fin >> c >> d;
    cout << "Прочитано обратно из файла: c = " << c << ", d = " << d << "\n\n";
}

void demoManipulators()
{
    cout << "--- 2) Манипуляторы потоков (setw, setprecision, hex, fixed...) ---\n";
    double pi = 3.14159265358979;
    int num = 255;

    cout << setw(12) << "Значение" << setw(12) << "Формат" << '\n';
    cout << setw(12) << pi << setw(12) << "по умолч." << '\n';
    cout << fixed << setprecision(2);
    cout << setw(12) << pi << setw(12) << "fixed(2)" << '\n';
    cout << setprecision(6) << defaultfloat;

    cout << "num = " << num
        << "  hex = " << hex << num
        << "  oct = " << oct << num
        << dec << "  (обратно в десятичной)\n";

    cout << setfill('*') << setw(15) << 42 << setfill(' ') << '\n';
    cout << showpos << 17 << " / " << -5 << noshowpos << "\n\n";
}

bool cipherFileStreams(const string& inFile, const string& outFile, const string& key)
{
    ifstream in(inFile, ios::binary);
    ofstream out(outFile, ios::binary);
    if (!in.is_open())
    {
        cout << "Не удалось открыть файл " << inFile << endl;
        return false;
    }
    if (key.empty()) { cout << "Пустой ключ\n"; return false; }

    char ch;
    size_t i = 0;
    while (in.get(ch))
    {
        out.put(static_cast<char>(ch ^ key[i % key.size()]));
        i++;
    }
    return true;
}

void demoStreamCipher()
{
    cout << "--- 3) Шифратор файлов на потоках (ifstream/ofstream) ---\n";
    {
        ofstream demo("demo8.txt");
        demo << "Демонстрация потокового шифратора, лабораторная 8.\n";
        demo << "Вторая строка текста для проверки.\n";
    }
    string key = "StreamKey";
    cipherFileStreams("demo8.txt", "enc8.dat", key);
    cipherFileStreams("enc8.dat", "dec8.txt", key);

    ifstream f1("demo8.txt", ios::binary), f2("dec8.txt", ios::binary);
    string s1((istreambuf_iterator<char>(f1)), istreambuf_iterator<char>());
    string s2((istreambuf_iterator<char>(f2)), istreambuf_iterator<char>());
    cout << "Файл после шифрования/дешифрования "
        << (s1 == s2 ? "СОВПАДАЕТ" : "НЕ совпадает") << " с исходным.\n\n";
}

void demoStreamState()
{
    cout << "--- 4) Управление состоянием потока (good/eof/fail/bad/clear) ---\n";


    istringstream iss("123 abc 456");
    int a, b;
    iss >> a;                         
    cout << "Прочитано a = " << a << ", состояние good() = " << iss.good() << '\n';

    iss >> b;                          
    cout << "Попытка прочитать число из \"abc\": fail() = " << iss.fail()
        << ", флаги rdstate() = " << iss.rdstate() << '\n';

    
    iss.clear();                       
    iss.ignore(numeric_limits<streamsize>::max(), ' ');
    iss >> b;
    cout << "После clear() и пропуска токена прочитано b = " << b
        << ", good() = " << iss.good() << '\n';

   
    ifstream fin("demo8.txt");
    string line;
    int lines = 0;
    while (getline(fin, line)) lines++;
    cout << "Прочитано строк до EOF: " << lines
        << ", eof() = " << fin.eof() << ", fail() = " << fin.fail() << '\n';
    fin.clear();    
    fin.seekg(0);   
    getline(fin, line);
    cout << "После clear()+seekg(0) снова читаем первую строку: \"" << line << "\"\n\n";
}

int main()
{
    cout << "===== Демонстрация: Лабораторная работа 8 =====\n\n";
    demoManipulators();
    demoStrokaStreams();
    demoStreamCipher();
    demoStreamState();
    cout << "Готово.\n";
    return 0;
}
