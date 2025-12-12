#include <iostream>
#include <string>
#include <vector>
#include <zlib.h>

// Function to compress a string into a vector of bytes
bool compressString(const std::string& str, std::vector<Bytef>& outCompressed) {
    // Get length of original data
    uLong srcLength = str.size();
    
    // Calculate max possible compressed size and resize output buffer
    uLong destLength = compressBound(srcLength);
    std::cout << "destLength: " << destLength << "\n\n";
    outCompressed.resize(destLength);

    // Compress the string
    int result = compress(outCompressed.data(), &destLength, 
                          reinterpret_cast<const Bytef*>(str.data()), srcLength);

    if (result != Z_OK) {
        std::cerr << "Compression failed: " << result << std::endl;
        return false;
    }

    // Resize buffer to actual compressed size
    outCompressed.resize(destLength);
    return true;
}

// Function to decompress a vector of bytes back into a string
bool decompressToString(const std::vector<Bytef>& compressedData, std::string& outString, uLong originalSize) {
    std::vector<Bytef> decompressedData(originalSize);

    int result = uncompress(decompressedData.data(), &originalSize, 
                            compressedData.data(), compressedData.size());

    if (result != Z_OK) {
        std::cerr << "Decompression failed: " << result << std::endl;
        return false;
    }

    // Convert bytes back to std::string
    outString = std::string(reinterpret_cast<char*>(decompressedData.data()), originalSize);
    return true;
}

int main() {
    std::string input = "Hello, zlib! This is a detailed compression example. "
                        "zlib is lightweight, fast, and reliable.";

    std::cout << "Original string (" << input.size() << " bytes):\n" << input << "\n\n";

    // Compress the input string
    std::vector<Bytef> compressedData;
    if (!compressString(input, compressedData)) {
        return 1;
    }

    std::cout << "Compressed size: " << compressedData.size() << " bytes\n\n";

    // Decompress it back
    std::string decompressed;
    if (!decompressToString(compressedData, decompressed, input.size())) {
        return 1;
    }

    std::cout << "Decompressed string (" << decompressed.size() << " bytes):\n" << decompressed << "\n";

    return 0;
}
