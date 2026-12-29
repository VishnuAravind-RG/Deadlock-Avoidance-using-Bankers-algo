#pragma once
#include <functional>
#include <algorithm>
#include <ostream>
#include <stdexcept>
#include <vector>

namespace banker {
template<class T>
void show(std::ostream& out, const std::vector<T>& values) {
    out << '[';
    for (std::size_t j = 0; j < values.size(); ++j)
        out << (j ? " " : "") << values[j];
    out << ']';
}

// A hypothetical completion releases only the allocation already held.
// The scheduler and the tutorial use the same decision procedure.
template<class Process>
bool check(const std::vector<Process>& jobs, const std::vector<int>& free,
           std::ostream* trace = nullptr) {
    if (free.empty() || *std::min_element(free.begin(), free.end()) < 0)
        throw std::invalid_argument("Expected nonnegative available resources");
    std::vector<long long> work(free.begin(), free.end());
    std::vector<bool> done;
    for (const auto& p : jobs) {
        done.push_back(p.status);
        if (p.status) continue;
        if (p.Need.size() != free.size() || p.Allocation.size() != free.size())
            throw std::invalid_argument("Resource dimensions disagree");
        for (std::size_t j = 0; j < work.size(); ++j)
            if (p.Need[j] < 0 || p.Allocation[j] < 0)
                throw std::invalid_argument("Negative need or allocation");
    }
    std::vector<int> sequence;
    bool progress;
    do {
        progress = false;
        for (std::size_t i = 0; i < jobs.size(); ++i) {
            const auto& p = jobs[i];
            if (done[i] || !std::equal(p.Need.begin(), p.Need.end(),
                                      work.begin(), std::less_equal<>{})) continue;
            if (trace) {
                *trace << "P" << p.id << " need ";
                show(*trace, p.Need);
                *trace << " <= work ";
                show(*trace, work);
                *trace << " + release ";
                show(*trace, p.Allocation);
            }
            for (std::size_t j = 0; j < work.size(); ++j)
                work[j] += p.Allocation[j];
            if (trace) {
                *trace << " -> ";
                show(*trace, work);
                *trace << '\n';
                sequence.push_back(p.id);
            }
            done[i] = progress = true;
        }
    } while (progress);

    bool safe = std::find(done.begin(), done.end(), false) == done.end();
    if (trace) {
        *trace << (safe ? "SAFE" : "UNSAFE") << " | completion order:";
        if (sequence.empty()) *trace << " none";
        for (int id : sequence) *trace << " P" << id;
        *trace << '\n';
        for (std::size_t i = 0; i < jobs.size(); ++i) {
            if (done[i]) continue;
            *trace << "P" << jobs[i].id << " short:";
            for (std::size_t j = 0; j < work.size(); ++j)
                if (jobs[i].Need[j] > work[j])
                    *trace << " R" << j << "=" << jobs[i].Need[j] - work[j];
            *trace << '\n';
        }
    }
    return safe;
}
}
