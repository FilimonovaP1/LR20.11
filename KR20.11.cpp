#include <bits/stdc++.h>          // Подключаем стандартные библиотеки
using namespace std;

// ---------------- Функция фитнесса ----------------

// Фитнесс: просто сумма битов индивида
int fitness(const vector<bool>& ind) {
    return accumulate(ind.begin(), ind.end(), 0);
}

// ---------------- Отбор (турнир) ----------------

// Турнир среди 2 случайных особей
vector<bool> tournament(const vector<vector<bool>>& pop) {
    int a = rand() % pop.size();  // выбираем случайный индекс A
    int b = rand() % pop.size();  // выбираем случайный индекс B

    // Возвращаем лучшего (у кого больше 1)
    return (fitness(pop[a]) > fitness(pop[b])) ? pop[a] : pop[b];
}

// ---------------- Кроссовер ----------------

// Одноточечный кроссовер
pair<vector<bool>, vector<bool>>
crossover(const vector<bool>& p1, const vector<bool>& p2) {

    // Точка разрыва — случайная позиция от 1 до 8
    int point = 1 + rand() % 8;

    // Создаём копии родителей
    vector<bool> c1 = p1;
    vector<bool> c2 = p2;

    // Обмениваем хвосты после точки разрыва
    for (int i = point; i < 10; i++) {
        c1[i] = p2[i];
        c2[i] = p1[i];
    }

    return {c1, c2};  // возвращаем двух детей
}

// ---------------- Мутация ----------------

// Вероятность мутации — по умолчанию 5%
void mutate(vector<bool>& ind, double pm = 0.05) {

    // Проходим по всем битам
    for (int i = 0; i < 10; i++)

        // Если случайное число < вероятности мутации — инвертируем бит
        if ((double)rand() / RAND_MAX < pm)
            ind[i] = !ind[i];
}

// ---------------- Основная функция ГА ----------------

vector<bool> geneticOnes(int popSize, int generations) {
    
    // Создаём популяцию: popSize строк по 10 бит
    vector<vector<bool>> population(popSize, vector<bool>(10));

    // --- Инициализация случайной популяции ---
    for (auto& ind : population)
        for (int i = 0; i < 10; i++)
            ind[i] = rand() % 2;  // каждый бит — 0 или 1

    // ======== ЭВОЛЮЦИОННЫЙ ЦИКЛ ========
    for (int gen = 0; gen < generations; gen++) {

        vector<vector<bool>> newPop;    // новая популяция

        // Создаём новую популяцию до нужного размера
        while (newPop.size() < popSize) {

            // --- Отбор ---
            auto parent1 = tournament(population);  // выбираем родителя 1
            auto parent2 = tournament(population);  // выбираем родителя 2

            // --- Кроссовер ---
            auto [child1, child2] = crossover(parent1, parent2);

            // --- Мутация ---
            mutate(child1);
            mutate(child2);

            // Добавляем детей в новую популяцию
            newPop.push_back(child1);
            if (newPop.size() < popSize)
                newPop.push_back(child2);
        }

        // Новое поколение заменяет старое
        population = std::move(newPop);
    }

    // --- Поиск лучшего индивида в последнем поколении ---
    return *max_element(
        population.begin(),
        population.end(),
        [](auto& a, auto& b) { return fitness(a) < fitness(b); }
    );
}

// ---------------- Точка входа ----------------

int main() {
    srand(time(NULL)); // Инициализация генератора случайных чисел

    int popSize = 20;
    int generations = 50;

    auto best = geneticOnes(popSize, generations);

    cout << "Best individual: ";
    for (bool b : best) cout << b;
    cout << "\nFitness = " << fitness(best) << endl;

    return 0;
}

/*
======================================
       Пример работы программы
======================================

Best individual: 1111111111
Fitness = 10

Либо другой возможный результат:

Best individual: 1111111101
Fitness = 9

Из-за случайности выполнения ГА результаты могут немного отличаться,
но обычно после 50 поколений алгоритм находит строку из 10 единиц.
*/
