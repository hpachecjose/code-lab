// hw_monitor_config.h
#pragma once

// Habilitações principais (defina via -D na linha de comando conforme necessário)
#ifndef HAVE_HW_MONITOR
#define HAVE_HW_MONITOR 1
#endif

#ifndef ENABLE_PROFILING
#define ENABLE_PROFILING 1
#endif

#ifndef ENABLE_MEMTRACE
#define ENABLE_MEMTRACE 0
#endif

#ifndef USE_PERF_EVENTS
#define USE_PERF_EVENTS 1
#endif

#ifndef USE_PAPI
#define USE_PAPI 0
#endif

#ifndef ENABLE_MSR_READ
#define ENABLE_MSR_READ 0
#endif

#ifndef ENABLE_SMBUS
#define ENABLE_SMBUS 0
#endif

#ifndef NO_HW_ACCESS
#define NO_HW_ACCESS 0
#endif




using namespace std;


class LogCPU{
    private:
    int id_cpu;
    bool active;
    std::string version;

    //Construtor da classe
    LogCPU(int setIdCpu, bool setActive);
    //Destrutor da classe
    ~LogCPU();
    //Métodos
    string getID_CPU();

    bool active();

    public:
    string mostra(){
      cin << "O resultado" << resultao
    }
};



class LogRAM{
    private:
    




    public:
};



class MotherBoard{
    private:
    




    public:
};