// Implementation for CPU scheduling derived classes.
// Do not add headers; rely on declarations from the judge.

#ifndef _SJTU_CPP_FINAL_SRC_HPP_
#define _SJTU_CPP_FINAL_SRC_HPP_

// The judge provides sjtu::Task, sjtu::CPUState, and base class sjtu::CPU
// with protected members: state (CPUState) and tasks (vector<Task>).

using namespace std;

typedef unsigned int uint;

namespace sjtu {

    class CPU_FCFS : public CPU {
    public:
        pair<CPUState, uint> run() override {
            // Remove any finished tasks at the front if present (time == 0)
            while (!tasks.empty() && tasks.front().time == 0) tasks.erase(tasks.begin());

            if (tasks.empty()) {
                state = idle;
                return make_pair(state, 0u);
            }

            // FCFS: run the earliest arrived task (front of vector)
            uint running_id = tasks.front().task_id;
            state = busy;

            // Execute one time unit
            if (tasks.front().time > 0) {
                --tasks.front().time;
                if (tasks.front().time == 0) {
                    tasks.erase(tasks.begin());
                }
            }

            return make_pair(state, running_id);
        }
    };

    class CPU_SRTF : public CPU {
    public:
        pair<CPUState, uint> run() override {
            // Remove finished tasks anywhere (time == 0) to keep container clean
            if (!tasks.empty()) {
                // Compact in-place to preserve relative order of remaining tasks
                size_t w = 0;
                for (size_t r = 0; r < tasks.size(); ++r) {
                    if (tasks[r].time != 0) {
                        if (w != r) tasks[w] = tasks[r];
                        ++w;
                    }
                }
                if (w != tasks.size()) tasks.resize(w);
            }

            if (tasks.empty()) {
                state = idle;
                return make_pair(state, 0u);
            }

            // Select task with smallest remaining time; tie-breaker: earliest arrival (lowest index)
            size_t idx = 0;
            for (size_t i = 1; i < tasks.size(); ++i) {
                if (tasks[i].time < tasks[idx].time) idx = i;
            }

            uint running_id = tasks[idx].task_id;
            state = busy;

            // Execute one time unit
            if (tasks[idx].time > 0) {
                --tasks[idx].time;
                if (tasks[idx].time == 0) {
                    tasks.erase(tasks.begin() + (long long)idx);
                }
            }

            return make_pair(state, running_id);
        }
    };

    class CPU_PRIORITY : public CPU {
    public:
        pair<CPUState, uint> run() override {
            // Remove finished tasks (time == 0)
            if (!tasks.empty()) {
                size_t w = 0;
                for (size_t r = 0; r < tasks.size(); ++r) {
                    if (tasks[r].time != 0) {
                        if (w != r) tasks[w] = tasks[r];
                        ++w;
                    }
                }
                if (w != tasks.size()) tasks.resize(w);
            }

            if (tasks.empty()) {
                state = idle;
                return make_pair(state, 0u);
            }

            // Select task with highest priority (lowest numeric value); tie: earliest arrival
            size_t idx = 0;
            for (size_t i = 1; i < tasks.size(); ++i) {
                if (tasks[i].priority < tasks[idx].priority) idx = i;
            }

            uint running_id = tasks[idx].task_id;
            state = busy;

            // Execute one time unit
            if (tasks[idx].time > 0) {
                --tasks[idx].time;
                if (tasks[idx].time == 0) {
                    tasks.erase(tasks.begin() + (long long)idx);
                }
            }

            return make_pair(state, running_id);
        }
    };
}

#endif

