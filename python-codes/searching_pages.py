def search_tables_on_page(url: str,
                          output_csv: str = "tables_found.csv") -> bool:
    """
    Acessa uma URL, procura por todas as tags <table>
    e salva cada tabela encontrada em um CSV separado.
    """

    print(f"[*] Attempting to access URL: {url}")

    # User-Agent para simular um navegador real.
    # Alguns sites bloqueiam requisições sem cabeçalho.
    headers = {
        "User-Agent":
        "Mozilla/5.0 (Windows NT 10.0; Win64; x64)"
    }

    try:
        # Cria requisição HTTP
        req = Request(url, headers=headers)

        # Realiza conexão com timeout de 10 segundos
        with urlopen(req, timeout=10) as response:

            print("[+] Successfully connected.")

            # Verifica se a resposta foi OK
            if response.getcode() != 200:
                print(f"[!] HTTP Error: {response.getcode()}")
                return False

            # Baixa todo o HTML da página
            html_content = response.read()

    except Exception as e:
        print(f"[!] Connection error: {e}")
        return False

    print("[*] Parsing HTML...")

    # Constrói a árvore DOM do HTML
    soup = BeautifulSoup(html_content, "html.parser")

    # Busca todas as tags <table>
    tables = soup.find_all("table")

    print(f"[*] Found {len(tables)} table(s).")

    if not tables:
        return False

    success_count = 0

    # Percorre cada tabela encontrada
    for i, table in enumerate(tables, start=1):

        filename = f"tables_found_{i}.csv"

        try:
            with open(filename,
                      "w",
                      newline="",
                      encoding="utf-8") as f:

                writer = csv.writer(f)

                # Percorre linhas da tabela
                for row in table.find_all("tr"):

                    # Captura células normais e cabeçalhos
                    cells = row.find_all(["td", "th"])

                    if cells:

                        # Extrai texto de cada célula
                        row_data = [
                            cell.get_text(strip=True)
                            for cell in cells
                        ]

                        writer.writerow(row_data)

            success_count += 1

        except Exception as e:
            print(f"[!] Error: {e}")

    return success_count > 0