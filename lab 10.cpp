#include "HEADER.h"
#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct SberBank {
    int balance; // структура банка
    string owner;
};

ostream& operator<<(ostream& os, const SberBank& acc) {
    os << acc.owner << ": " << acc.balance << " rub"; // правило вывода нового типа данных (перегрузка operator<<)
    return os;
}

int Main() {
    MyPipeline<int> pipeline;
    pipeline.AddStep("*12", [](int x) {return x * 12; });
    pipeline.AddStep("square", [](int x) {return x * x; });
    pipeline.AddStep("+20", [](int x) {return x +20; });

    cout << pipeline << endl;
    int res = pipeline.Run(5);

    cout << "result= " << res << endl;
    vector<int> tr = pipeline.Trace(5);

    for (int i = 0; i < tr.size(); i++) {
        cout << tr[i] << " ";
    }

    MyPipeline<string> st;
    st.AddStep("+DenBekker", [](string s) {return s+"DenBekker"; });
    st.AddStep("DENDEN+", [](string s) {return "DENDEN" + s; });
    st.AddStep("+#1", [](string s) {return s + "#1"; });

    cout << st << endl;
    string res2 = st.Run("HI!");

    cout << "result2= " << res2 << endl;
    vector<string> tr_st = st.Trace("HI!");

    for (int i = 0; i < tr_st.size(); i++) {
        cout << tr_st[i] << " ";
    }

    MyPipeline<SberBank> bk;

    // шаг 1 прибавляем 100 рублей
    bk.AddStep("+ 100", [](SberBank acc) {
        return SberBank{ acc.balance + 100, acc.owner };
        });

    // шаг 2 умножаем баланс на 2
    bk.AddStep("x2", [](SberBank acc) {
        return SberBank{ acc.balance * 2, acc.owner };
        });

    // шаг 3 добавляем статус Premium
    bk.AddStep("Premium", [](SberBank acc) {
        return SberBank{ acc.balance, acc.owner + " (Premium)" };
        });

    cout << bk << endl;

    SberBank start{ 500, "Alice" };
    SberBank resultBank = bk.Run(start);

    cout << "result3= " << resultBank << endl;
    vector<SberBank> tr_bk = bk.Trace(start); // вывод результата для нового типа данных

    for (int i = 0; i < tr_bk.size(); i++) {
        cout << tr_bk[i] << endl;
    }

    try {
        MyPipeline<int> p;
        p.RemoveStep(100);
    }
    catch (const out_of_range& e) {
        cout << "bred: " << e.what() << endl;
    }

    try {
        MyPipeline<int> p;
        p.AddStep("", [](int x) { return x; });
    }
    catch (const invalid_argument& e) {
        cout << "bred: " << e.what() << endl;
    }
}