#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <signal.h>
#include <bits/stdc++.h>



void write_primes_to_file(std::string filename, std::vector<long long int> primes) {
    std::ofstream output(filename);

    for (int prime : primes) {
        output << std::to_string(prime) << std::endl;
    }

    output.close();
}

std::vector<long long int> read_primes_from_file(std::string filename) {
    std::ifstream input(filename);
    std::vector<long long int> primes;
    std::string buffer;

    while (getline(input, buffer)) {
        primes.push_back(std::stoi(buffer));
    }

    input.close();
    return primes;
}

bool is_prime(int target, std::vector<long long int> primes) {
    for (int prime : primes) {
        if (target % prime == 0 && target != prime) {
            return false;
        }
    }
    return true;
}

volatile sig_atomic_t keep_running = 1;

void signal_handler(int signum) {
    if (signum == SIGINT) {
        std::cout << "Ctrl-C detected. Writing current primes and quitting..." << std::endl;
        keep_running = 0;
    }
}

int main (int argc, char* argv[]) {

    signal(SIGINT, signal_handler);

    std::vector<long long int> primes = read_primes_from_file("Primes.txt");

    long long int limit;
    long long int original = primes.size();
    if (argc < 2) {
        limit = primes.size() + 100;
    } else {
        limit = primes.size() + std::stoi(argv[1]);
    }
    bool verbose = false;
    if (argc < 3) {
        verbose = false;
    } else {
        std::string verbosity(argv[2]);
        if (verbosity.compare("true") == 0) {
            verbose = true;
        }
    }

    std::cout << "Finding " << limit << " more primes! Starting at " << primes[primes.size() - 1] + 1 << std::endl;

    auto start = std::chrono::high_resolution_clock::now();
    
    long long int index = primes[primes.size() - 1] + 1;
    while (primes.size() < limit && keep_running == 1) {
        if (verbose) {
            std::cout << std::to_string(index);
        }
        if (is_prime(index, primes)) {
            if (verbose) {
                std::cout << " #" << std::to_string(primes.size() - original)  << std::endl;
            }
            primes.push_back(index);
        } else {
            if (verbose) {
                std::cout << "\r" << std::flush;
            }
        }
        index++;
    }

    auto stop = std::chrono::high_resolution_clock::now();
    std::string scale = "milliseconds";
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);
    

    std::cout << "It took " << duration.count() << " " << scale << " to find " << std::to_string(limit - original) << " primes up to " << primes[primes.size() - 1] << std::endl;

    write_primes_to_file("Primes.txt", primes);

    return 0;
}   