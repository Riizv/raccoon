#pragma once

#include <cstddef>     // std::size_t
#include <filesystem>  // std::filesystem::path
#include <string>      // std::string
#include <memory>

// Count regular files in current dir
std::size_t count_regular_files(const std::filesystem::path& dir);

// Wypełnia tablicę names nazwami plików (maks. capacity elementów).
// Zwraca liczbę faktycznie zapisanych nazw.
std::size_t collect_file_names(const std::filesystem::path& dir,
                               std::string* names,
                               std::size_t capacity);

// Wypisuje count nazw z tablicy names.
void print_file_names(const std::string* names, std::size_t count);


// Skanuje katalog dir i zwraca dynamiczną tablicę nazw plików.
// count otrzymuje liczbę elementów w tablicy.
std::unique_ptr<std::string[]> scan_file_names(const std::filesystem::path& dir, std::size_t& count);

// Skanuje bieżący katalog i wypisuje jego pliki. Zwraca 0 lub 1.
int file_explore();
