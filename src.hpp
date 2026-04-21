// CPU scheduling implementations. Only modify TODO parts per problem statement.

#ifndef _SJTU_CPP_FINAL_CPU_HPP_
#define _SJTU_CPP_FINAL_CPU_HPP_

# include <vector>
# include "task.hpp"

using namespace std;

typedef unsigned int uint;

namespace sjtu {
    // CPU base class, modifications is not allowed.
    class CPU {
    protected:
        CPUState state;
        vector<Task> tasks;

    public:
        CPU() : tasks() {
            state = idle;
        }

        // Add a new task.
        int addTask(const Task &t) {
            tasks.push_back(t);
            return 1;
        }

        // Change the priority of one process, return 1 if success and return 0 if fail.
        int changePriority(uint task_id, uint priority) {
            for (auto &task: tasks)
                if (task.task_id == task_id) {
                    task.priority = priority;
                    return 1;
                }
            return 0;
        }

        virtual pair<CPUState, uint> run() = 0;

        virtual ~ CPU() = default;
    };

    // FCFS method based CPU.
    class CPU_FCFS : public CPU {
    public:
        pair<CPUState, uint> run() override {
            while (!tasks.empty() && tasks.front().time == 0) tasks.erase(tasks.begin());

            if (tasks.empty()) {
                state = idle;
                return make_pair(state, 0u);
            }

            uint running_id = tasks.front().task_id;
            state = busy;

            if (tasks.front().time > 0) {
                --tasks.front().time;
                if (tasks.front().time == 0) tasks.erase(tasks.begin());
            }

            return make_pair(state, running_id);
        }
    };

    // SRTF method based CPU.
    class CPU_SRTF : public CPU {
    public:
        pair<CPUState, uint> run() override {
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

            size_t idx = 0;
            for (size_t i = 1; i < tasks.size(); ++i) {
                if (tasks[i].time < tasks[idx].time) idx = i;
            }

            uint running_id = tasks[idx].task_id;
            state = busy;

            if (tasks[idx].time > 0) {
                --tasks[idx].time;
                if (tasks[idx].time == 0) tasks.erase(tasks.begin() + (long long)idx);
            }

            return make_pair(state, running_id);
        }
    };

    // priority method based CPU.
    class CPU_PRIORITY : public CPU {
    public:
        pair<CPUState, uint> run() override {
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

            size_t idx = 0;
            for (size_t i = 1; i < tasks.size(); ++i) {
                if (tasks[i].priority < tasks[idx].priority) idx = i;
            }

            uint running_id = tasks[idx].task_id;
            state = busy;

            if (tasks[idx].time > 0) {
                --tasks[idx].time;
                if (tasks[idx].time == 0) tasks.erase(tasks.begin() + (long long)idx);
            }

            return make_pair(state, running_id);
        }
    };
}

#endif
