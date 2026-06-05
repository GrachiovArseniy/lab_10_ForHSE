#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <functional>
#include <stdexcept>

using namespace std; 
template<class T>

class MyPipeline {

private:
    vector<pair<string, function <T(T)>>> steps;

public:
    MyPipeline() = default;

    size_t Size() const {
        return steps.size();
    }

    bool Empty() const {
        if (steps.size() == 0) {
            return true;
        }
        else {
            return false;
        }
    }

    void Clear() {
        steps.clear();
    }

    template<class F>

    void AddStep(const std::string& name, F func) {
        if (name.empty()) {
            throw invalid_argument("name is bad");
        }

        steps.push_back(make_pair(name, func));
    }

    void RemoveStep(size_t index) {
        if (index < steps.size()) {
            steps.erase(steps.begin()+index);
        }
        else {
            throw out_of_range("index is bad");
        }
    }

    T Run(T value) const {
        T current = value;

        for (size_t i = 0; i < steps.size(); i++) {
            current = steps[i].second(current);
        }

        return current;
    }

    vector<T> Trace(T value) const {
        vector<T> result;
        T current = value;

        for (size_t i = 0; i < steps.size(); i++) {
            current = steps[i].second(current);
            result.push_back(current);
        }

        return result;
    }

    friend ostream& operator<<(ostream& os, const MyPipeline<T>& p) {
        os << "in cont" << p.steps.size() << "steps\n";

        for (size_t i = 0; i < p.steps.size(); i++) {
            os << "  " << i << p.steps[i].first << "\n";
        }

        return os;
    }
};