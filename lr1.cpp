#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <algorithm>

using namespace std;

// ==================== 1. Публичная версия ====================
class AbiturientPublic {
public:
    string lastName;
    string firstName;
    string patronymic;
    string address;
    int mathScore;
    int rusScore;
    int infScore;

    // Конструктор по умолчанию – инициализирует все поля
    AbiturientPublic()
        : lastName(""), firstName(""), patronymic(""), address(""),
        mathScore(0), rusScore(0), infScore(0) {
    }

    int sum() const {
        return mathScore + rusScore + infScore;
    }

    void show() const {
        cout << lastName << " " << firstName << " " << patronymic
            << ", адрес: " << address
            << ", баллы: мат=" << mathScore << ", рус=" << rusScore << ", инф=" << infScore
            << ", сумма=" << sum() << endl;
    }
};

// ==================== 2. Приватная версия ====================
class AbiturientPrivate {
private:
    string lastName;
    string firstName;
    string patronymic;
    string address;
    int mathScore;
    int rusScore;
    int infScore;

public:
    // Конструктор по умолчанию
    AbiturientPrivate()
        : lastName(""), firstName(""), patronymic(""), address(""),
        mathScore(0), rusScore(0), infScore(0) {
    }

    void setLastName(const string& val) { lastName = val; }
    void setFirstName(const string& val) { firstName = val; }
    void setPatronymic(const string& val) { patronymic = val; }
    void setAddress(const string& val) { address = val; }
    void setMathScore(int val) { mathScore = val; }
    void setRusScore(int val) { rusScore = val; }
    void setInfScore(int val) { infScore = val; }

    string getLastName()   const { return lastName; }
    string getFirstName()  const { return firstName; }
    string getPatronymic() const { return patronymic; }
    string getAddress()    const { return address; }
    int getMathScore()     const { return mathScore; }
    int getRusScore()      const { return rusScore; }
    int getInfScore()      const { return infScore; }

    int sum() const {
        return getMathScore() + getRusScore() + getInfScore();
    }

    void show() const {
        cout << getLastName() << " " << getFirstName() << " " << getPatronymic()
            << ", адрес: " << getAddress()
            << ", баллы: мат=" << getMathScore() << ", рус=" << getRusScore()
            << ", инф=" << getInfScore()
            << ", сумма=" << sum() << endl;
    }
};

// ========== Вспомогательная функция для топ-5 ==========
template<typename T>
vector<T> getTop5(const vector<T>& v) {
    vector<T> copy = v;
    sort(copy.begin(), copy.end(),
        [](const T& a, const T& b) { return a.sum() > b.sum(); });
    if (copy.size() > 5) copy.resize(5);
    return copy;
}

// ==================== Главная функция ====================
int main() {
    setlocale(LC_ALL, "");
    ofstream fout("abiturients.txt");
    fout << "Иванов,Иван,Иванович,Москва,85,78,92\n"
        << "Петров,Петр,Петрович,СПб,45,60,30\n"
        << "Сидорова,Анна,Сергеевна,Казань,70,65,88\n"
        << "Козлов,Дмитрий,Алексеевич,Новосибирск,39,55,70\n"
        << "Смирнова,Елена,Владимировна,Екатеринбург,95,90,100\n"
        << "Васильев,Алексей,Андреевич,НижнийНовгород,50,42,35\n"
        << "Кузнецова,Мария,Петровна,Ростов,88,79,91\n"
        << "Новиков,Артем,Игоревич,Самара,60,55,48\n";
    fout.close();

    vector<AbiturientPublic>   pubList;
    vector<AbiturientPrivate>  privList;

    ifstream fin("abiturients.txt");
    string line;

    while (getline(fin, line)) {
        int p1 = line.find(',');
        int p2 = line.find(',', p1 + 1);
        int p3 = line.find(',', p2 + 1);
        int p4 = line.find(',', p3 + 1);
        int p5 = line.find(',', p4 + 1);
        int p6 = line.find(',', p5 + 1);

        string lastName = line.substr(0, p1);
        string firstName = line.substr(p1 + 1, p2 - p1 - 1);
        string patronymic = line.substr(p2 + 1, p3 - p2 - 1);
        string address = line.substr(p3 + 1, p4 - p3 - 1);
        int mathSc = atoi(line.substr(p4 + 1, p5 - p4 - 1).c_str());
        int rusSc = atoi(line.substr(p5 + 1, p6 - p5 - 1).c_str());
        int infSc = atoi(line.substr(p6 + 1).c_str());

        AbiturientPublic wp;
        wp.lastName = lastName;
        wp.firstName = firstName;
        wp.patronymic = patronymic;
        wp.address = address;
        wp.mathScore = mathSc;
        wp.rusScore = rusSc;
        wp.infScore = infSc;
        pubList.push_back(wp);

        AbiturientPrivate wp2;
        wp2.setLastName(lastName);
        wp2.setFirstName(firstName);
        wp2.setPatronymic(patronymic);
        wp2.setAddress(address);
        wp2.setMathScore(mathSc);
        wp2.setRusScore(rusSc);
        wp2.setInfScore(infSc);
        privList.push_back(wp2);
    }
    fin.close();

    int minMath, minRus, minInf, requiredSum;

    cout << "Введите минимальный проходной балл по МАТЕМАТИКЕ: ";
    cin >> minMath;
    cout << "Введите минимальный проходной балл по РУССКОМУ языку: ";
    cin >> minRus;
    cout << "Введите минимальный проходной балл по ИНФОРМАТИКЕ: ";
    cin >> minInf;
    cout << "Введите заданную сумму баллов (для пункта б): ";
    cin >> requiredSum;

    // ========== PUBLIC ==========
    cout << "\n========== PUBLIC (прямой доступ к полям) ==========\n";
    cout << "\n--- Все абитуриенты ---\n";
    for (const auto& a : pubList) a.show();

    cout << "\n--- а) Абитуриенты с баллом ниже проходного ---\n";
    for (const auto& a : pubList) {
        if (a.mathScore < minMath || a.rusScore < minRus || a.infScore < minInf)
            a.show();
    }

    cout << "\n--- б) Сумма баллов >= " << requiredSum << " ---\n";
    for (const auto& a : pubList) {
        if (a.sum() >= requiredSum)
            a.show();
    }

    cout << "\n--- в) 5 абитуриентов с самой высокой суммой баллов ---\n";
    vector<AbiturientPublic> topPub = getTop5(pubList);
    for (size_t i = 0; i < topPub.size(); ++i) {
        cout << i + 1 << ". ";
        topPub[i].show();
    }

    // ========== PRIVATE ==========
    cout << "\n========== PRIVATE (доступ только через set/get) ==========\n";
    cout << "\n--- Все абитуриенты ---\n";
    for (const auto& a : privList) a.show();

    cout << "\n--- а) Абитуриенты с баллом ниже проходного ---\n";
    for (const auto& a : privList) {
        if (a.getMathScore() < minMath || a.getRusScore() < minRus || a.getInfScore() < minInf)
            a.show();
    }

    cout << "\n--- б) Сумма баллов >= " << requiredSum << " ---\n";
    for (const auto& a : privList) {
        if (a.sum() >= requiredSum)
            a.show();
    }

    cout << "\n--- в) 5 абитуриентов с самой высокой суммой баллов ---\n";
    vector<AbiturientPrivate> topPriv = getTop5(privList);
    for (size_t i = 0; i < topPriv.size(); ++i) {
        cout << i + 1 << ". ";
        topPriv[i].show();
    }

    return 0;
}