#include "kvector.h"
#include "klist.h"
#include <iostream>
#include <stdexcept>

int failures = 0;
void check(const char* name, bool passed) {
    std::cout << (passed ? "[PASS] " : "[FAIL] ") << name << '\n';
    if (!passed) ++failures;
}

int main() {
    KVector vector;
    check("vector initial state", vector.empty() && vector.size() == 0 && vector.begin() == vector.end());
    vector.push_back(10); vector.push_back(20); vector.push_back(30);
    check("vector insert and growth", vector.size() == 3 && vector.at(0) == 10 && vector.at(2) == 30);
    int sum = 0;
    for (KVector::Iterator it = vector.begin(); it != vector.end(); ++it) sum += *it;
    check("vector iterator and random access", sum == 60 && *(vector.begin() + 1) == 20);
    vector.pop_back();
    check("vector pop", vector.size() == 2 && vector.at(1) == 20);
    bool negative = false, pastEnd = false, emptyPop = false;
    try { vector.at(-1); } catch (const std::out_of_range&) { negative = true; }
    try { vector.at(2); } catch (const std::out_of_range&) { pastEnd = true; }
    check("vector bounds", negative && pastEnd);
    KVector vectorCopy(vector);
    KVector vectorAssigned; vectorAssigned = vectorCopy;
    vector.at(0) = 99;
    check("vector deep copy", vectorCopy.at(0) == 10 && vectorAssigned.at(0) == 10);
    vector.pop_back(); vector.pop_back();
    try { vector.pop_back(); } catch (const std::out_of_range&) { emptyPop = true; }
    check("vector empty pop", vector.empty() && emptyPop);

    KList list;
    check("list initial state", list.empty() && list.size() == 0 && list.begin() == list.end());
    list.push_front(10); list.push_front(20); list.push_front(30);
    int expected[] = {30, 20, 10};
    int index = 0;
    bool order = true;
    for (KList::Iterator it = list.begin(); it != list.end(); it++) {
        if (index >= 3 || *it != expected[index]) order = false;
        ++index;
    }
    check("list insert and traversal", order && index == 3 && list.size() == 3);
    KList listCopy(list);
    KList listAssigned; listAssigned = list;
    list.pop_front();
    check("list pop", list.size() == 2 && *list.begin() == 20);
    check("list deep copy", listCopy.size() == 3 && *listCopy.begin() == 30 && *listAssigned.begin() == 30);
    list.pop_front(); list.pop_front();
    bool listEmptyPop = false;
    try { list.pop_front(); } catch (const std::out_of_range&) { listEmptyPop = true; }
    check("list empty pop", list.empty() && list.begin() == list.end() && listEmptyPop);
    std::cout << "Failures: " << failures << '\n';
    return failures == 0 ? 0 : 1;
}
