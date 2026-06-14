# Imperativo
O foco é em dizer ao computador exatamente como fazer uma tarefa, passo a passo, alterando o estado do programa por meio de comandos sequenciais, variáveis, loops e condicionais.

Exemplo:
----------------------------
inicialize total como 0
para cada número na lista:
    adicione o número ao total
mostre o total
----------------------------

## Procedural
É uma extensão do imperativo. Ele organiza o código em procedimentos (funções ou sub-rotinas) que são blocos reutilizáveis de código, facilitando a modularidade e manutenção. Ainda foca no "como" fazer, mas com procedimentos que podem ser chamados várias vezes.

Exemplo de código em Python

def bake_cake():
    mix_ingredients()
    preheat_oven()
    bake()
    decorate()

def mix_ingredients():
    print("Mixing ingredients")

def preheat_oven():
    print("Preheating oven")

def bake():
    print("Baking the cake")

def decorate():
    print("Decorating the cake")

bake_cake()



## Orientada a objetos
