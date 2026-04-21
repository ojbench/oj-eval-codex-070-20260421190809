# include <bits/stdc++.h>
# include "cpu.hpp"

using namespace std;
using sjtu::CPU;
using sjtu::CPU_FCFS;
using sjtu::CPU_SRTF;
using sjtu::CPU_PRIORITY;
using sjtu::CPUState;

namespace cpu_testing {
    enum operationType {AddTask, ChangePriority};
    struct Operation {
        operationType type; unsigned trig_time; sjtu::Task task;
        Operation(operationType _t, unsigned tt, const sjtu::Task &tk): type(_t), trig_time(tt), task(tk) {}
    };
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m; if(!(cin>>m)) return 0; vector<cpu_testing::Operation> ops; ops.reserve(m);
    for(int i=0;i<m;++i){ int op; unsigned tr; cin>>op>>tr; if(op==0){ unsigned id,p,t; cin>>id>>p>>t; ops.emplace_back(cpu_testing::AddTask,tr,sjtu::Task(id,p,t)); } else { unsigned id,p; cin>>id>>p; ops.emplace_back(cpu_testing::ChangePriority,tr,sjtu::Task(id,p)); } }
    int CPUType; cin>>CPUType;
    CPU *processor=nullptr; if(CPUType==0) processor=new CPU_FCFS(); else if(CPUType==1) processor=new CPU_SRTF(); else processor=new CPU_PRIORITY();
    vector<pair<CPUState,unsigned>> ans; int time=0,cur=0; while(time<=1000){ while(cur<(int)ops.size() && ops[cur].trig_time==(unsigned)time){ int success=0; if(ops[cur].type==cpu_testing::AddTask) success=processor->addTask(ops[cur].task); else success=processor->changePriority(ops[cur].task.task_id, ops[cur].task.priority); ++cur; }
        ans.push_back(processor->run()); ++time; }
    for(auto &log: ans){ if(log.first==sjtu::busy && log.second==0){ cerr<<"[Error] Busy CPU is not processing any task.\n"; return 1; } if(log.first==sjtu::idle && log.second!=0){ cerr<<"[Error] Idle CPU is still processing tasks.\n"; return 1; } cout<<log.first<<" "<<log.second<<"\n"; }
    delete processor; return 0; }

