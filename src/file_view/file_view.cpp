#include "file_view.h"
#include <filesystem>
#include <iostream>


namespace fs = std::filesystem;
std::size_t count_regular_files(const fs::path& dir)
{
    std::size_t count = 0;

    for (auto const& dir_entry : fs::directory_iterator{dir})
    {
        if (fs::is_regular_file(dir_entry.path()))
        {
            ++count;
        }
    }

    return count;
}

std::size_t collect_file_names(const fs::path& dir, std::string* names, std::size_t capacity)
{
    std::size_t i = 0;

    for (auto const& dir_entry : fs::directory_iterator{dir})
    {
        if (fs::is_regular_file(dir_entry.path()) && i < capacity)
        {
            names[i] = dir_entry.path().filename().string();
            ++i;
        }
    }

    return i;
}

void print_file_names(const std::string* names, std::size_t count)
{
    for (std::size_t i = 0; i < count; ++i)
    {
        std::cout << names[i] << '\n';
    }
}

std::unique_ptr<std::string[]> scan_file_names(const fs::path& dir, std::size_t& count)
{
    count = count_regular_files(dir);

    auto names = std::make_unique<std::string[]>(count);
    count = collect_file_names(dir, names.get(), count);

    return names;
}

int file_explore()
{
    try
    {
        const fs::path target{"."};

        const std::size_t count = count_regular_files(target);
        auto names = std::make_unique<std::string[]>(count); // tablica dynamiczna, samo się zwalnia

        const std::size_t filled = collect_file_names(target, names.get(), count);
        print_file_names(names.get(), filled);
    }
    catch (const fs::filesystem_error& ex)
    {
        std::cerr << "Error occurred during file operations!\n" << ex.what() << '\n';
        return 1;
    }

    return 0;
}
