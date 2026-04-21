# ifndef _SJTU_CPP_FINAL_CPU_HPP_
# define _SJTU_CPP_FINAL_CPU_HPP_

# include <vector>
# include "task.hpp"

using namespace std;

typedef unsigned int uint;

namespace sjtu {
    class CPU {
    protected:
        CPUState state;
        vector<Task> tasks;

    public:
        CPU() : tasks() { state = idle; }
        int addTask(const Task &t) { tasks.push_back(t); return 1; }
        int changePriority(uint task_id, uint priority) {
            for (auto &task: tasks) if (task.task_id == task_id) { task.priority = priority; return 1; }
            return 0;
        }
        virtual pair<CPUState, uint> run() = 0;
        virtual ~ CPU() = default;
    };
}

// Include derived implementations after CPU base is defined
# include "../src.hpp"

# endif
