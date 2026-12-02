// hash.cpp
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>
#include <openssl/sha.h>

// Function to compute the SHA-256 hash of a given string
std::string sha256(const std::string& user_input) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, user_input.c_str(), user_input.size());
    SHA256_Final(hash, &sha256);

    std::stringstream ss;
    for (int i = 0; i < SHA256_DIGEST_LENGTH; ++i) {
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)hash[i];
    }
    return ss.str();
}
