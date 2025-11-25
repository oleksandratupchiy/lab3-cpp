#include <iostream>
#include <thread>
#include <latch>
#include <syncstream>
#include <chrono>
#include <vector>

using namespace std;

latch start_signal(4);
latch a_done(1);
latch b_done(2);
latch c_done(1);
latch d_done(1);
latch e_done(1);
latch f_done(2);
latch g_done(1);
latch h_done(1);
latch i_done(1);

void f(char name, int index) {
    osyncstream(cout) << "З набору " << name << " виконано дію " << index << "." << endl;
}

void run_range(char name, int start, int end) {
    for (int i = start; i <= end; ++i) {
        f(name, i);
    }
}

void thread1_body() {
    start_signal.arrive_and_wait();

    run_range('b', 1, 4);
    b_done.count_down();

    a_done.wait();
    run_range('d', 1, 6);
    d_done.count_down();

    run_range('g', 1, 6);
    g_done.count_down();

    run_range('j', 6, 9);
}

void thread2_body() {
    start_signal.arrive_and_wait();

    run_range('b', 5, 8);
    b_done.count_down();

    a_done.wait();
    run_range('e', 1, 7);
    e_done.count_down();

    g_done.wait();
    run_range('j', 1, 5);
}

void thread3_body() {
    start_signal.arrive_and_wait();

    run_range('c', 1, 6);
    c_done.count_down();

    b_done.wait();

    run_range('f', 1, 4);
    f_done.arrive_and_wait();

    e_done.wait();
    run_range('i', 1, 5);
    i_done.count_down();
}

void thread4_body() {
    start_signal.arrive_and_wait();

    run_range('a', 1, 4);
    a_done.count_down();

    c_done.wait();
    b_done.wait();

    run_range('f', 5, 7);
    f_done.arrive_and_wait();

    d_done.wait();
    run_range('h', 1, 7);
    h_done.count_down();

    i_done.wait();
    run_range('k', 1, 4);
}

int main() {
    system("chcp 65001");
    osyncstream(cout) << "Обчислення розпочато." << endl;

    {
        jthread t1(thread1_body);
        jthread t2(thread2_body);
        jthread t3(thread3_body);
        jthread t4(thread4_body);
    }

    osyncstream(cout) << "Обчислення завершено." << endl;
    return 0;
}