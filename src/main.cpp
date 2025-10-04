#include <ranges>
#include <filesystem>
#include <fstream>
#include <cstdlib>
#include <print>

#include "decoder.hpp"
#include "encoder.hpp"

#define MAKE_ERRC() std::make_error_code(std::errc { errno })

namespace fs = std::filesystem;

static constexpr std::string_view description = ""
                                                "Usage: HufEncoder [OPTION]... FILE...\n"
                                                "Encodes FILE(s) using the Huffman Encoding algorithm.\n"
                                                "\n"
                                                "   -h, --help                  Shows this help and exits\n"
                                                "   (-c|-d), --compress         Compress FILE(s) using the Huffman algorithm\n"
                                                "            --decompress       Decompresses the .huf FILE(s) that have been encoded\n"
                                                "   -s, --stat                  Shows stats like bytes compressed for each file and the compression ratio.";

template <bool WithHelp = false>
void printError(std::string_view error)
{
    std::println(std::cerr, "error: {}", error);
    if constexpr (WithHelp) {
        std::println(std::cerr, "\n{}", description);
    }
}

int main(int argc, char** argv)
{
    auto args = std::ranges::subrange { argv + 1, argv + argc }
              | std::views::transform([](char const* str) { return std::string_view { str }; });

    struct {
        std::vector<std::filesystem::path> files {};
        std::optional<bool> shouldCompress {};
        bool showStat {};
    } options;

    for (auto arg : args) {
        if (arg.starts_with("-")) {
            if (arg == "-h" || arg == "--help") {
                printError<true>("");
                return EXIT_SUCCESS;
            }

            if (arg == "-d" || arg == "--decompress") {
                if (options.shouldCompress.has_value() && *options.shouldCompress) {
                    printError<true>("cannot have both `-c` and`-d` options together.");
                    return EXIT_FAILURE;
                }
                options.shouldCompress = false;
            } else if (arg == "-c" || arg == "--compress") {
                if (options.shouldCompress.has_value() && !*options.shouldCompress) {
                    printError<true>("cannot have both `-c` and`-d` options together.");
                    return EXIT_FAILURE;
                }
                options.shouldCompress = true;
            } else if (arg == "-s" || arg == "--show") {
                options.showStat = true;
            } else {
                printError(std::format("unknown option value '{}'", arg));
                return EXIT_FAILURE;
            }
        } else {
            auto file = fs::path { arg };
            if (!fs::exists(file)) {
                printError(std::format("'{}' does not exist.", file.c_str()));
                return EXIT_FAILURE;
            }
            options.files.emplace_back(std::move(file));
        }
    }

    if (!options.shouldCompress.has_value()) {
        options.shouldCompress = true;
    }

    if (options.files.empty()) {
        printError<true>(std::format("no files specified for {}", *options.shouldCompress ? "compression" : "decompression"));
        return EXIT_FAILURE;
    }

    if (*options.shouldCompress) {
        for (auto const& file : options.files) {
            std::ifstream fin { file, std::ios::binary };
            if (!fin.is_open()) {
                printError(std::format("failed to compress {}: {}", file.c_str(), MAKE_ERRC().message()));
                continue;
            }

            std::ofstream fout { file.string() + ".huf", std::ios::binary | std::ios::trunc };
            if (!fout.is_open()) {
                printError(std::format("failed to compress {}: {}", file.c_str(), MAKE_ERRC().message()));
                continue;
            }

            auto encodeResult = HuffmanEncoder::encodeData(fin, fout);
            if (!encodeResult) {
                printError(std::format("failed to compress {}: {}", file.c_str(), encodeResult.error().message()));
            }

            if (options.showStat) {
                isize originalSize     = fs::file_size(file);
                isize compressedSize   = *encodeResult / 8;
                float compressionRatio = (static_cast<float>(originalSize - compressedSize) / originalSize) * 100.f;
                std::println("-- {} --", file.c_str());
                std::println("\tOriginal size: {}", originalSize);
                std::println("\tCompressed size: {}", compressedSize);
                std::println("\tCompression Ratio: {:.2f}%", compressionRatio);
            }
        }
    } else {
        for (auto const& file : options.files) {
            std::ifstream fin { file, std::ios::binary };
            if (!fin.is_open()) {
                printError(std::format("failed to decompress {}: {}", file.c_str(), MAKE_ERRC().message()));
                continue;
            }

            auto const outputFile = fs::path { file.stem().string() + ".dec" };
            std::ofstream fout { outputFile, std::ios::binary | std::ios::trunc };
            if (!fout.is_open()) {
                printError(std::format("failed to decompress {}: {}", file.c_str(), MAKE_ERRC().message()));
                continue;
            }

            auto decodeResult = HuffmanEncoder::decodeData(fin, fout);
            if (!decodeResult) {
                printError(std::format("failed to decompress {}: {}", file.c_str(), decodeResult.error().message()));
            }

            if (options.showStat) {
                auto [originalSize, decompressedSize] = *decodeResult;
                std::println("-- {} --", outputFile.c_str());
                std::println("\tOriginal size: {}", originalSize);
                std::println("\tDecompressed size: {}", decompressedSize);
            }
        }
    }
}