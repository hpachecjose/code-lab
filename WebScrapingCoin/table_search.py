#!/usr/bin/env python3
# -*- coding: utf-8 -*-
#-------------------------------------------------------------------------------#
#   Script: table_search.py                                                     #
#   Author: M. Hister                                                           #
#   Date:   2026-06-10                                                         #
#   Brief:  A script to scrape tables from a given URL using BeautifulSoup.     #
#-------------------------------------------------------------------------------#

import csv
from typing import List
from bs4 import BeautifulSoup
from urllib.request import urlopen, Request


def search_tables_on_page(url: str, output_csv: str = "tables_found.csv") -> bool:
    """
    Scrapes all HTML tables from a given URL and saves them to a CSV file.

    Args:
        url: The URL of the website to scrape.
        output_csv: The path to the output CSV file.
    
    Returns:
        True if tables were found and saved, False otherwise.
    """
    print(f"[*] Attempting to access URL: {url}")
    
    headers = {
        "User-Agent": "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 "
                      "(KHTML, like Gecko) Chrome/91.0.4472.124 Safari/537.36"
    }

    try:
        req = Request(url, headers=headers)
        with urlopen(req, timeout=10) as response:
            print("[+] Successfully connected to the website.")
            if response.getcode() != 200:
                print(f"[!] Received HTTP status code: {response.getcode()}")
                return False
            html_content = response.read()
    except Exception as e:
        print(f"[!] Error accessing URL: {e}")
        return False

    print("[*] Parsing HTML content...")
    soup = BeautifulSoup(html_content, "html.parser")
    
    # Find all table elements
    tables = soup.find_all("table")
    print(f"[*] Found {len(tables)} table(s) on the page.")

    if not tables:
        print("[!] No tables found.")
        return False

    # Save each table to a separate CSV
    success_count = 0
    for i, table in enumerate(tables, 1):
        table_name = f"table_{i}.csv"
        table_path = f"{output_csv.replace('.csv', '')}_{i}.csv"
        
        print(f"[*] Saving table {i} to {table_path}...")
        
        try:
            with open(table_path, 'w', newline='', encoding='utf-8') as f:
                writer = csv.writer(f)
                
                for row in table.find_all("tr"):    # Match TRs in tables
                    cells = row.find_all(["td", "th"])
                    if cells:  # Skip empty rows
                        row_data = [cell.get_text(strip=True) for cell in cells]
                        writer.writerow(row_data)
            
            print(f"[+] Successfully saved table {i}.")
            success_count += 1
        except Exception as e:
            print(f"[!] Error saving table {i}: {e}")

    if success_count > 0:
        print(f"\n[***] Successfully saved {success_count} out of {len(tables)} table(s).")
        return True
    else:
        print("[!] Failed to save any tables.")
        return False


def main():
    """Main function to handle user input and execution."""
    print("=" * 60)
    print("HTML Table Scraper")
    print("=" * 60)

    url = input("Enter the URL to scrape: ").strip()
    if not url:
        print("[!] URL cannot be empty.")
        return

    output_file = input("Enter the output CSV filename (default: tables_found.csv): ").strip()
    if not output_file:
        output_file = "tables_found.csv"

    print("\n" + "-" * 60)
    success = search_tables_on_page(url, output_file)
    print("-" * 60)
    
    if success:
        print("[OK] Script completed successfully!")
    else:
        print("[ERROR] Script failed. Please check the URL and try again.")
    print("=" * 60)


if __name__ == "__main__":
    main()