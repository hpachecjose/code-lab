-- Obtendo o serviço MarketplaceService
-- usado para interagir com a loja do Roblox,
-- como verificar produtos, game passes, etc.
local MarketplaceService = game:GetService("MarketplaceService")

-- Substitua pelo ID do seu Game Pass
-- Aqui se define o ID do Game Pass que quer consultar. Este ID
-- deve ser substituído pelo número real do seu Game Pass.
local productId = 0000000

-- Usa-se `pcall` para chamar a função `GetProductInfo` de forma
-- segura, evitando que erros quebrem o script. Se houver um erro,
-- `pcall` retornará false e a mensagem de erro, e o script não
-- será interrompido.

-- `GetProductInfo` retorna informações sobre o produto de forma segura.
local success, productInfo = pcall(function()
    return MarketplaceService:GetProductInfo(productId, Enum.InfoType.GamePass)
end)

-- Condicional para verificar se o pcall foi bem sucedido e se o produto existe
if success and productInfo then
    -- Verifica se o produto está à venda
    if productInfo.IsForSale then
        print("Pass Name: " .. productInfo.Name)
        print("Price in Robux: " .. productInfo.PriceInRobux)
        print("Description: " .. productInfo.Description)
    else
        print("Este produto não está à venda")
    end
else
    -- Caso o pcall tenha falhado ou o produto não exista
    print("Erro ao obter informações do produto ou produto inválido")
end