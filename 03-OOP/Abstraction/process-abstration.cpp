#include <iostream>
#include <string>
#include <stdexcept>

// Classe base abstrata
class ProcessIDFunc {
protected:
    std::string id;
public:
    ProcessIDFunc(const std::string& id) : id(id) {
        if (typeid(*this) == typeid(ProcessIDFunc)) {
            throw std::runtime_error("Não se pode instanciar uma classe abstrata!");
        }
    }
    virtual ~ProcessIDFunc() = default;
    std::string getId() const { return id; }
};

// Classe auxiliar Entrada
class Entrada {
    std::string localEntrada;
    std::string dataEntrada;
public:
    Entrada(const std::string& local, const std::string& data)
        : localEntrada(local), dataEntrada(data) {}

    void getEntrada() const {
        std::cout << "localEntrada: " << localEntrada << ", dataEntrada: " << dataEntrada << std::endl;
    }
};

// Subclasse: Processo de Entrada
class InputProcessFunc : public ProcessIDFunc {
    std::string timestamp;
    std::string local;
    std::string serie;
public:
    InputProcessFunc(const std::string& timestamp, const std::string& local, const std::string& serie)
        : ProcessIDFunc("InputProcessFunc"), timestamp(timestamp), local(local), serie(serie) {}

    Entrada geraEntrada() const {
        return Entrada(local, timestamp);
    }
};

// Classe auxiliar Saida
class Saida {
    std::string localSaida;
    std::string dataSaida;
public:
    Saida(const std::string& local, const std::string& data)
        : localSaida(local), dataSaida(data) {}

    void getSaida() const {
        std::cout << "localSaida: " << localSaida << ", dataSaida: " << dataSaida << std::endl;
    }
};

// Subclasse: Processo de Saída
class OutputProcessFunc : public ProcessIDFunc {
    std::string timestamp;
    std::string local;
    std::string serie;
public:
    OutputProcessFunc(const std::string& timestamp, const std::string& local, const std::string& serie)
        : ProcessIDFunc("OutputProcessFunc"), timestamp(timestamp), local(local), serie(serie) {}

    Saida geraSaida() const {
        return Saida(local, timestamp);
    }
};