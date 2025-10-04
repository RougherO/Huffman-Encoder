#include <ranges>
#include <filesystem>
#include <fstream>
#include <cstdlib>

#include "decoder.hpp"
#include "encoder.hpp"

namespace fs = std::filesystem;

static constexpr std::string_view description = ""
                                                "Usage: HufEncoder [OPTION]... FILE...\n"
                                                "Encodes FILE(s) using the Huffman Encoding algorithm.\n"
                                                "\n"
                                                "   -h, --help                  Shows this help and exits\n"
                                                "   (-c|-d), --compress         Compress FILE(s) using the Huffman algorithm\n"
                                                "            --decompress       Decompresses the .huf FILE(s) that have been encoded\n";

int main(int argc, char** argv)
{
    auto args = std::ranges::subrange { argv + 1, argv + argc }
              | std::views::transform([](char const* str) { return std::string_view { str }; });

    struct {
        std::vector<std::filesystem::path> files;
        std::optional<bool> shouldCompress {};
    } options;

    auto constexpr print_error = [](std::string_view error) {
        std::cerr << error << std::endl;
        std::cerr << description << std::endl;
    };

    for (auto arg : args) {
        if (arg.starts_with("-")) {
            if (arg == "-h" || arg == "--help") {
                print_error("");
                return EXIT_SUCCESS;
            }

            if (arg == "-d" || arg == "--decompress") {
                if (options.shouldCompress.has_value() && *options.shouldCompress) {
                    print_error("Cannot have both `-c` and`-d` options together.");
                    return EXIT_FAILURE;
                }
                options.shouldCompress = false;
            } else if (arg == "-c" || arg == "--compress") {
                if (options.shouldCompress.has_value() && !*options.shouldCompress) {
                    print_error("Cannot have both `-c` and`-d` options together.");
                    return EXIT_FAILURE;
                }
                options.shouldCompress = true;
            }
        } else {
            auto file = fs::path { arg };
            if (!fs::exists(file)) {
                print_error(std::format("'{}' does not exist.", file.c_str()));
                return EXIT_FAILURE;
            }
            options.files.emplace_back(std::move(file));
        }
    }

    if (!options.shouldCompress.has_value()) {
        options.shouldCompress = true;
    }

    if (options.files.empty()) {
        print_error(std::format("No files specified for {}", *options.shouldCompress ? "compression" : "decompression"));
        return EXIT_FAILURE;
    }

    if (*options.shouldCompress) {
        for (auto const& file : options.files) {
            std::ifstream fin { file, std::ios::binary };
            if (!fin.is_open()) {
                std::cerr << std::make_error_code(std::errc { errno }).message() << std::endl;
                continue;
            }
            std::ofstream fout { file.string() + ".huf", std::ios::binary | std::ios::trunc };
            if (!fout.is_open()) {
                std::cerr << std::make_error_code(std::errc { errno }).message() << std::endl;
                continue;
            }
            HuffmanEncoder::encodeData(fin, fout);
        }
    } else {
        for (auto const& file : options.files) {
            std::ifstream fin { file, std::ios::binary };
            if (!fin.is_open()) {
                std::cerr << std::make_error_code(std::errc { errno }).message() << std::endl;
                continue;
            }
            std::ofstream fout { file.stem().string() + ".dec", std::ios::binary | std::ios::trunc };
            if (!fout.is_open()) {
                std::cerr << std::make_error_code(std::errc { errno }).message() << std::endl;
                continue;
            }
            HuffmanEncoder::decodeData(fin, fout);
        }
    }
}