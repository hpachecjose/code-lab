local MarketplaceService = game:GetService("MarketplaceService")
local Players = game:GetService("Players")

-- Coloque aqui o ID do seu Game Pass
local GAME_PASS_ID = 1446889337  

-- Função que dá o benefício ao jogador
local function giveBenefit(player)
	-- Exemplo: aumenta a velocidade
	player.CharacterAdded:Connect(function(character)
		local humanoid = character:WaitForChild("Humanoid")
		humanoid.WalkSpeed = 30 -- normal é 16
	end)
end

-- Checa se o jogador tem o Game Pass ao entrar
local function onPlayerAdded(player)
	local success, hasPass = pcall(function()
		return MarketplaceService:UserOwnsGamePassAsync(player.UserId, GAME_PASS_ID)
	end)

	if success and hasPass then
		print(player.Name .. " tem o Game Pass!")
		giveBenefit(player)
	else
		print(player.Name .. " não tem o Game Pass.")
	end
end

Players.PlayerAdded:Connect(onPlayerAdded)
