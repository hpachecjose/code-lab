#--------------------------------
# Função que monta o circuito de QFT para 2 qubits
#--------------------------------

def QFT_2qubit():
    from qiskit from import QuantumCircuit
    from qiskit import ClassicalRegister
    from qiskit import QuantumCircuit

#--------------------------------
    Q = QuantumRegister(2, name = 'j')
    C = ClassicalRegister(2, name = 'c')
    QC = QuantumCircuit(Q, C, name = 'QFT_2qubit')
#--------------------------------

    QC.h(Q[1])
    Rk(QC, Q[0], Q[1], 2, 1.0)
    QC.barrier()
    QC.h(Q[0])
    QC.barrier()
    QC.swap(Q[0], Q[1]) # Pota swap
    QC.barrier()
    QC.measure(Q, C)
    print ('QFT_2qubit():FUNCIONA!')
    return QC
#--------------------------------
#--------------------------------
# Função que define a porta Rk usando a porta cu1:
#--------------------------------
    def Rk(QC, Q_CONTROL, Q_TARGET, k, a):
        import math as MT; PI = MT.pi
        QC.cu1(a*2.0*PI/2.0**k, Q_CONTROL, Q_TARGET)
        return None
#--------------------------------