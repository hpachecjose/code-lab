#!/usr/bin/env python3

import subprocess
import re
import sys
from datetime import datetime

def check_root():
    """Verifica se o script está sendo executado como root (necessário para iwlist)."""
    try:
        result = subprocess.run(['id', '-u'], capture_output=True, text=True)
        return result.stdout.strip() == '0'
    except Exception:
        return False

def get_wireless_interface():
    """Detecta automaticamente a interface sem fio (ex: wlan0, wlp2s0)."""
    try:
        result = subprocess.run(['iw', 'dev'], capture_output=True, text=True)
        lines = result.stdout.splitlines()
        for line in lines:
            match = re.search(r'interface\s+(\w+)', line)
            if match:
                iface = match.group(1)
                # Verifica se a interface está disponível
                phy = re.search(r'phy#\d+', line)
                if phy:
                    return iface
        return None
    except Exception as e:
        print(f"[!] Erro ao detectar interface: {e}")
        return None

def scan_wifi_iwlist(interface):
    """Realiza o escaneamento usando iwlist (requer root)."""
    print(f"[\033[36m*\033[0m] Escaneando redes com \033[1m{interface}\033[0m (modo iwlist)...")
    try:
        result = subprocess.run(['iwlist', interface, 'scan'], capture_output=True, text=True, timeout=15)
        cells = re.split(r'Cell \d+ - ', result.stdout)[1:]
        networks = []

        for cell in cells:
            bssid = re.search(r'Address: ([\w:]+)', cell)
            ssid = re.search(r'ESSID:"(.+)"', cell)
            channel = re.search(r'Channel:(\d+)', cell)
            freq = re.search(r'Frequency:(\d+\.\d+)', cell)
            signal = re.search(r'Quality=(?:\d+/\d+|(\d+)%?)\s+Signal level=(-\d+)', cell)
            encryption = re.search(r'Encryption key:(on|off)', cell)

            # Determinar criptografia
            crypto = "WEP ou WPA" if encryption and encryption.group(1) == 'on' else "Aberta"

            # Extração mais robusta da potência do sinal
            signal_dbm = signal.group(2) if signal else "N/A"

            net = {
                'BSSID': bssid.group(1) if bssid else 'N/A',
                'SSID': ssid.group(1) if ssid else 'N/A',
                'Channel': channel.group(1) if channel else 'N/A',
                'Frequency': freq.group(1) if freq else 'N/A',
                'Signal (dBm)': signal_dbm,
                'Encryption': crypto
            }
            networks.append(net)
        return networks
    except subprocess.TimeoutExpired:
        print("[!] Timeout ao escanear. Interface ocupada ou sem permissão?")
        return []
    except Exception as e:
        print(f"[!] Erro ao escanear com iwlist: {e}")
        return []

def scan_wifi_nmcli():
    """Realiza o escaneamento usando nmcli (não requer root, mas pode ser mais lento)."""
    print("[\033[36m*\033[0m] Escaneando redes com \033[1mnmcli\033[0m (modo alternativo)...")
    try:
        result = subprocess.run(['nmcli', '-f', 'SSID,BSSID,CHAN,SECURITY,SIGNAL', 'dev', 'wifi', 'list'], 
                                capture_output=True, text=True, timeout=15)
        lines = result.stdout.strip().splitlines()[1:]  # Pula o cabeçalho
        networks = []

        for line in lines:
            parts = re.split(r'\s{2,}', line.strip())  # Separa por múltiplos espaços
            if len(parts) >= 5:
                signal_val = parts[-1]
                ssid = parts[0] or "N/A"
                bssid = parts[1] or "N/A"
                channel = "N/A"
                # nmcli não mostra canal? podemos estimar por frequência se necessário
                crypto = "Aberta" if 'none' in parts[3].lower() else parts[3]
                crypto = "WPA/WPA2" if 'wpa' in crypto.lower() else crypto
                networks.append({
                    'BSSID': bssid,
                    'SSID': ssid,
                    'Channel': channel,
                    'Frequency': 'N/A',
                    'Signal (dBm)': f"{int(signal_val)-100}" if signal_val != '--' else 'N/A',
                    'Encryption': crypto
                })
        return networks
    except Exception as e:
        print(f"[!] Erro com nmcli: {e}")
        return []

def print_results(networks):
    """Exibe os resultados de forma organizada."""
    print("\n" + "="*90)
    print(f" {'REDES WI-FI DETECTADAS':^80} ")
    print("="*90)
    print(f"{'SSID':<20} {'BSSID':<18} {'Canal':<6} {'Sinal (dBm)':<12} {'Criptografia':<15}")
    print("-"*90)

    for net in networks:
        ssid = net['SSID'][:19]
        bssid = net['BSSID']
        chan = net['Channel']
        sig = net['Signal (dBm)']
        crypto = net['Encryption']
        print(f"{ssid:<20} {bssid:<18} {chan:<6} {sig:<12} {crypto:<15}")
    print("-"*90)
    print(f"Total de redes encontradas: {len(networks)} | Horário: {datetime.now().strftime('%H:%M:%S')}\n")

def main():
    print(f"[\033[32m+\033[0m] Iniciando escaneamento Wi-Fi em {datetime.now().strftime('%Y-%m-%d')}")
    
    interface = get_wireless_interface()
    if not interface:
        print("[!] Nenhuma interface sem fio encontrada. Verifique seu adaptador Wi-Fi.")
        sys.exit(1)
    
    print(f"[\033[32m*\033[0m] Interface detectada: \033[1m{interface}\033[0m")

    networks = []

    if check_root():
        networks = scan_wifi_iwlist(interface)
    else:
        print("[\033[33m!\033[0m] Permissões de root não detectadas. Usando \033[1mnmcli\033[0m (modo fallback).")
        print("    Para melhores resultados, execute com sudo.")
        networks = scan_wifi_nmcli()
    
    if networks:
        print_results(networks)
    else:
        print("[\033[31m-\033[0m] Nenhuma rede encontrada. Tente novamente com sudo ou verifique o adaptador.")

if __name__ == "__main__":
    main()