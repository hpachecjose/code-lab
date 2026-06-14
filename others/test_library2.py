class Aluno:
    def __init__(self, nome, nota1, nota2):
        self.nome = nome
        self.nota1 = nota1
        self.nota2 = nota2

    # Método de cálculo das notas da instância aluno
    def calcula_notas(self):
        self.resultadoNotas = (self.nota1 + self.nota2) / 2
        return self.resultadoNotas  # Adiciona o retorno da média calculada

# Criando uma instância da classe Aluno
aluno1 = Aluno('Amanda', 19, 34)

# Chamando o método calcula_notas e imprimindo o resultado
print(aluno1.calcula_notas())  # Saída: 26.5

#Criando outra instância de Aluno
aluno2 = Aluno('Beto', 100,34)

#Chamando o método da instância  e imprimindo o resultado
print(aluno2.calcula_notas())  # Saída: 67.0

#Método que analiza as notas e vê quem tirou a nota mais alta
def analiza_notas():
    nota_final1 = aluno1.calcula_notas()
    nota_final2 = aluno2.calcula_notas()
    if(nota_final1 == nota_final2):
        print("Ambos alunos tem a mesma nota")
    elif(nota_final1 > nota_final2):
        print("Aluno 1 tem a nota mais alta")
