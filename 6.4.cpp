#include <iostream>
#include <vector>
#include <set>
#include <utility>

using namespace std;

//Функция записи переменных в множество
set<int> ReadClause() {
    set<int> clause;
    int x;

    while (cin >> x && x != 0) {
        clause.insert(x);
    }

    return clause;
}
//Функция проверки резолюции
bool CheckResolution(set<int> a, set<int> b, int x, const set<int>& result) {
    if (x <= 0) {
        return false;
    }

    if (!a.count(x) || !b.count(-x)) {
        swap(a, b);
    }

    if (!a.count(x) || !b.count(-x)) {
        return false;
    }

    a.erase(x);
    b.erase(-x);

    a.insert(b.begin(), b.end());

    return a == result;
}
/*
Формат входных данных
В первой строке 2 целых числа n - число дизъюнктов исходной КНФ 
и m - количество шагов резолюционного вывода
В следующих n строках задаются дизъюнкты исходной КНФ. 
Каждый дизъюнкт представляет собой последовательность ненулевых целых чисел
Заканчивающуюся 0. Число a обозначает литерал 
x_{|a|}, если a > 0 и not x_{|a|}, если a < 0
В следующих m строках задаются шаги резолюционного вывода в формате
a b p l_1 l_2 ... l_k 0, где
a, b - номера родительских дизъюнктов
p - номер переменной по которой производится резолюция
l_1, l_2 ... l_k - литералы предпологаемой резольвенты
Формат выходных данных
Для каждого из m шагов выводится строка формата
Ci: OK, если резольвента с номером i корректно получена, и
Ci: ERROR в противном случае
В последней строке выводится ACCEPT, если все шаги резолюционоого вывода
корректны  и последний выведенных дизъюнкт пуст, REJECT в противном случае
*/
int main() {
    int n, m;
    cin >> n >> m;

    vector<set<int>> cnf(n + m + 1);
    vector<bool> valid(n + m + 1, false);

    for (int i = 1; i <= n; ++i) {
        cnf[i] = ReadClause();
        valid[i] = true;
    }

    bool correct = true;

    for (int i = n + 1; i <= n + m; ++i) {
        int a, b, x;
        cin >> a >> b >> x;

        cnf[i] = ReadClause();

        valid[i] = a > 0 && a < i &&
                   b > 0 && b < i &&
                   valid[a] && valid[b] &&
                   CheckResolution(cnf[a], cnf[b], x, cnf[i]);

        if (valid[i]) {
            cout << "C" << i << ": OK\n";
        } else {
            cout << "C" << i << ": ERROR\n";
            correct = false;
        }
    }

    if (correct && m > 0 && cnf[n + m].empty()) {
        cout << "ACCEPT\n";
    } else {
        cout << "REJECT\n";
    }
}
/*
Пример 1
Входные данные
4 4
1 2 0
-1 3 0
-2 3 0
-3 0
2 4 3 -1 0
3 4 3 -2 0
1 5 1 2 0
7 6 2 0 
Выходные данные
C5: OK
C6: OK
C7: OK
C8: OK
ACCEPT
Пример 2
4 4
1 2 0
-1 3 0
-2 3 0
-3 0
2 4 3 1 0
3 4 3 -2 0
1 5 1 2 0
7 6 2 0 
Выходные данные
C5: ERROR
C6: OK
C7: ERROR
C8: ERROR
REJECT
*/