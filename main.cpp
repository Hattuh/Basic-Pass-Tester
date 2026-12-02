// main.cpp
#include <iostream>
#include <string>
#include <vector>
#include <ctime>    // For C-style timing
#include <cctype>   // For character checks
#include <iomanip>  // For std::setw

// Forward declaration of the sha256 function from hash.cpp
std::string sha256(const std::string& user_input);

// Function to generate all combinations of a given length
// This implementation is compatible with C++98.
std::vector<std::string> generate_combinations(int length, const std::string& chars) {
    std::vector<std::string> combinations;
    std::string current_combo(length, chars[0]);
    int char_set_size = chars.size();

    long long total_combinations = 1;
    for (int i = 0; i < length; ++i) {
        total_combinations *= char_set_size;
    }

    for (long long i = 0; i < total_combinations; ++i) {
        long long num = i;
        for (int j = 0; j < length; ++j) {
            current_combo[length - 1 - j] = chars[num % char_set_size];
            num /= char_set_size;
        }
        combinations.push_back(current_combo);
    }
    return combinations;
}

// The brute-force cracking function
std::string brute_force(const std::string& target_hash, int length = 4) {
    long long counter = 0;
    const std::string chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    
    std::cout << "Generating combinations..." << std::endl;
    std::vector<std::string> combinations = generate_combinations(length, chars);
    std::cout << "Starting brute-force attack on " << combinations.size() << " combinations." << std::endl;

    // Begin Cracking the Password
    // Using a const_iterator instead of a range-based for loop
    for (std::vector<std::string>::const_iterator it = combinations.begin(); it != combinations.end(); ++it) {
        std::string combination = *it; // Dereference the iterator

        // Hash the current combination
        std::string hashed_combination = sha256(combination);
        
        // How many looked at
        counter++;
        
        // Compare the hashed combination with the target hash
        if (hashed_combination == target_hash) {
            std::cout << "Password found: " << combination << std::endl;
            std::cout << "Looked at " << counter << " combinations." << std::endl;
            return combination;
        }
    }

    // If none of the combinations match - not found
    std::cout << "Password not found." << std::endl;
    return "";
}

int main() {
    std::string user_text;
    // User enters their 4 character password
    std::cout << "Enter text to hash: ";
    std::getline(std::cin, user_text);

    // Start the timer using C-style clock()
    clock_t start_time = clock();
    
    std::string target_hash = sha256(user_text);
    
    // Call the brute force function
    brute_force(target_hash);
    
    // Stop the timer
    clock_t end_time = clock();
    
    // Calculate the elapsed time in seconds
    // CLOCKS_PER_SEC is a standard constant
    double elapsed_time = static_cast<double>(end_time - start_time) / CLOCKS_PER_SEC;
    
    // Show the time results in seconds
    std::cout << std::fixed << std::setprecision(4);
    std::cout << "Execution time: " << elapsed_time << " seconds" << std::endl;
    std::cout << "Target hash: " << target_hash << std::endl;
    
    return 0;
}
