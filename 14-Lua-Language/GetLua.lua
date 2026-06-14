function dividir(a, b)
  return a / b
end

-- Caso de sucesso
local sucesso1, resultado1 = pcall(dividir, 10, 2)
print(sucesso1, resultado1) -- Saída: true 5

-- Caso de erro (divisão por zero)
local sucesso2, erro2 = pcall(dividir, 10, 0)
print(sucesso2, erro2) -- Saída: false attempt to divide by zero

-- Caso de erro (tipo incorreto)
local sucesso3, erro3 = pcall(dividir, "a", 2)
print(sucesso3, erro3) -- Saída: false attempt to perform arithmetic on a string value