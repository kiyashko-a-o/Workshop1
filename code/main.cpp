#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <iomanip>

using namespace std;

// Структура для хранения результатов
struct Stats {
    int n;               // число измерений
    double sum;          // сумма значений
    double mean;         // среднее арифметическое
    double sumsq;        // сумма квадратов отклонений
    double var;          // несмещённая дисперсия
    double sd;           // стандартное отклонение
    double sd_mean;      // погрешность среднего
};

// Функция чтения данных из файла (формат: номер пробел значение)
vector<double> read_data(const string& filename) {
    vector<double> data;
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Ошибка: не удалось открыть файл " << filename << endl;
        return data;
    }
    int idx;
    double val;
    while (file >> idx >> val) {
        data.push_back(val);
    }
    file.close();
    return data;
}

// Вычисление статистик по выборке
Stats compute_stats(const vector<double>& data) {
    Stats s;
    s.n = data.size();
    if (s.n == 0) return s;

    // среднее
    s.sum = 0.0;
    for (double v : data) s.sum += v;
    s.mean = s.sum / s.n;

    // сумма квадратов отклонений
    s.sumsq = 0.0;
    for (double v : data) {
        double d = v - s.mean;
        s.sumsq += d * d;
    }

    // несмещённая дисперсия, стандартное отклонение, погрешность среднего
    s.var = s.sumsq / (s.n - 1);
    s.sd = sqrt(s.var);
    s.sd_mean = s.sd / sqrt(static_cast<double>(s.n));

    return s;
}

int main() {
    // Задаём имя файла с данными (должен лежать в той же папке)
    string filename = "precise.dat";
    vector<double> data = read_data(filename);
    if (data.empty()) {
        return 1;
    }

    Stats s = compute_stats(data);

    // Константы для расчёта погрешностей
    const double gamma0 = 5e-7;           // относительная погрешность опорного генератора
    const double T0_prec = 0.001;          // T0 для точной серии (мс)
    const double t_student = 2.0096;       // коэффициент Стьюдента для P=0.95, df=49
    const double delta_instr = gamma0 * s.mean + T0_prec;  // приборная погрешность по формуле

    // Случайная составляющая погрешности
    double delta_rand = t_student * s.sd_mean;

    // Итоговая погрешность (квадратурное сложение)
    double delta_total = sqrt(delta_rand * delta_rand + delta_instr * delta_instr);

    // Вывод результатов
    cout << fixed << setprecision(12);
    cout << "========== РЕЗУЛЬТАТЫ ОБРАБОТКИ ТОЧНОЙ СЕРИИ ==========\n";
    cout << "Количество измерений n          = " << s.n << "\n";
    cout << "Сумма T_i                       = " << s.sum << " мс\n";
    cout << "Среднее T                        = " << s.mean << " мс\n";
    cout << "Сумма квадратов отклонений      = " << s.sumsq << " мс^2\n";
    cout << "Несмещённая дисперсия s^2        = " << s.var << " мс^2\n";
    cout << "Стандартное отклонение s         = " << s.sd << " мс\n";
    cout << "Погрешность среднего s_mean      = " << s.sd_mean << " мс\n";
    cout << "Коэффициент Стьюдента t          = " << t_student << "\n";
    cout << "Случайная погрешность Δ_rand     = " << delta_rand << " мс\n";
    cout << "Приборная погрешность Δ_instr    = " << delta_instr << " мс\n";
    cout << "Итоговая погрешность Δ_total     = " << delta_total << " мс\n";
    cout << "Окончательный результат: T = (" << s.mean << " ± " << delta_total << ") мс\n";
    cout << "=======================================================\n";

    return 0;
}