#include <iostream>
#include <iomanip>

using namespace std;

bool inputNumber(double &x, double minValue, double maxValue, string text)
{
    cout << text;
    cin >> x;

    if (cin.fail())
    {
        cout << "Ошибка: нужно ввести число.\n";
        cin.clear();
        cin.ignore(1000, '\n');
        return false;
    }

    if (x < minValue || x > maxValue)
    {
        cout << "Ошибка: значение вне допустимых пределов.\n";
        return false;
    }

    return true;
}

void directCalc()
{
    double volume, workers, factTime, normTime;

    cout << "\n--- Прямой расчет ---\n";

    if (!inputNumber(volume, 0, 1000000000, "Введите объем продукции: "))
        return;
    if (!inputNumber(workers, 1, 1000000, "Введите численность персонала: "))
        return;
    if (!inputNumber(factTime, 1, 8760, "Введите фактическое время (часы): "))
        return;
    if (!inputNumber(normTime, 1, 8760, "Введите нормативное время (часы): "))
        return;

    double productivity = volume / workers;
    double coef = factTime / normTime * 100;
    double reserve = 100 - coef;

    cout << fixed << setprecision(2);
    cout << "\nРезультаты:\n";
    cout << "Производительность труда: " << productivity << endl;
    cout << "Коэффициент использования времени: " << coef << "%" << endl;
    cout << "Резервы роста: " << reserve << "%" << endl;

    if (reserve > 0)
        cout << "Есть резерв для повышения эффективности.\n";
    else if (reserve < 0)
        cout << "Фактическое время больше нормативного.\n";
    else
        cout << "Норматив времени использован полностью.\n";
}

void reverseCalc()
{
    double normTime, targetCoef;

    cout << "\n--- Обратный расчет ---\n";

    if (!inputNumber(normTime, 1, 8760, "Введите нормативное время (часы): "))
        return;
    if (!inputNumber(targetCoef, 0.01, 100, "Введите целевой коэффициент (%): "))
        return;

    double needTime = targetCoef * normTime / 100;

    cout << fixed << setprecision(2);
    cout << "\nНеобходимое рабочее время: " << needTime << " часов\n";
}

int main()
{
    int choice = -1;

    while (choice != 0)
    {
        cout << "\n==============================\n";
        cout << " Расчет эффективности труда\n";
        cout << "==============================\n";
        cout << "1. Прямой расчет\n";
        cout << "2. Обратный расчет\n";
        cout << "0. Выход\n";
        cout << "Выберите пункт: ";

        cin >> choice;

        if (cin.fail())
        {
            cout << "Ошибка: нужно ввести номер пункта.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1;
            continue;
        }

        if (choice == 1)
            directCalc();
        else if (choice == 2)
            reverseCalc();
        else if (choice == 0)
            cout << "Выход из программы.\n";
        else
            cout << "Такого пункта нет.\n";
    }

    return 0;
}
