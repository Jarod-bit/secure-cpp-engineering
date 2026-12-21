
#include <cassert>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <ctime>
#include <string>
#include <stdexcept>

// Encrypt or decrypt a source string using the provided key.
std::string encrypt_decrypt(const std::string& source,
    const std::string& key)
{
    const auto key_length = key.length();
    const auto source_length = source.length();

    // Validate the input data.
    if (key.empty() || source.empty())
    {
        throw std::invalid_argument("Source and key cannot be empty.");
    }

    assert(key_length > 0);
    assert(source_length > 0);

    std::string output = source;

    // Apply XOR to each character and repeat the key as needed.
    for (size_t i = 0; i < source_length; ++i)
    {
        output[i] = source[i] ^ key[i % key_length];
    }

    // Verify that the output length matches the source length.
    assert(output.length() == source_length);

    return output;
}

// Read the contents of a file into a string.
std::string read_file(const std::string& filename)
{
    std::ifstream input_file(filename, std::ios::binary);

    // Verify that the file opened successfully.
    if (!input_file.is_open())
    {
        throw std::runtime_error("Unable to open file: " + filename);
    }

    // Load the entire file into a string stream.
    std::ostringstream file_stream;
    file_stream << input_file.rdbuf();

    input_file.close();

    return file_stream.str();
}

// Extract the student name from the first line of the input file.
std::string get_student_name(const std::string& string_data)
{
    std::string student_name;

    size_t pos = string_data.find('\n');

    if (pos != std::string::npos)
    {
        student_name = string_data.substr(0, pos);
    }

    // Remove the carriage return from Windows text files.
    if (!student_name.empty() && student_name.back() == '\r')
    {
        student_name.pop_back();
    }

    return student_name;
}

// Save the processed data using the required file format.
void save_data_file(const std::string& filename,
    const std::string& student_name,
    const std::string& key,
    const std::string& data)
{
    std::ofstream output_file(filename, std::ios::binary);

    // Verify that the output file opened successfully.
    if (!output_file.is_open())
    {
        throw std::runtime_error("Unable to create file: " + filename);
    }

    // Obtain the current local date.
    std::time_t current_time = std::time(nullptr);
    std::tm local_time{};

    if (localtime_s(&local_time, &current_time) != 0)
    {
        throw std::runtime_error("Unable to obtain the current date.");
    }

    // Line 1: Student name.
    output_file << student_name << '\n';

    // Line 2: Date in yyyy-mm-dd format.
    output_file << std::put_time(&local_time, "%Y-%m-%d") << '\n';

    // Line 3: Encryption key.
    output_file << key << '\n';

    // Line 4+: Encrypted or decrypted data.
    output_file << data;

    // Check whether the data was written successfully.
    if (!output_file)
    {
        throw std::runtime_error("Unable to write file: " + filename);
    }

    output_file.close();
}

int main()
{
    std::cout << "Encryption Decryption Test!" << std::endl;

    try
    {
        // Define the required file names and encryption key.
        const std::string file_name = "inputdatafile.txt";
        const std::string encrypted_file_name = "encrypteddatafile.txt";
        const std::string decrypted_file_name = "decrytpteddatafile.txt";
        const std::string key = "password";

        // Read the original input data.
        const std::string source_string = read_file(file_name);

        // Extract the student's name.
        const std::string student_name =
            get_student_name(source_string);

        // Encrypt the original data.
        const std::string encrypted_string =
            encrypt_decrypt(source_string, key);

        // Save the encrypted data.
        save_data_file(encrypted_file_name, student_name,
            key, encrypted_string);

        // Decrypt the encrypted data using the same key.
        const std::string decrypted_string =
            encrypt_decrypt(encrypted_string, key);

        // Save the decrypted data.
        save_data_file(decrypted_file_name, student_name,
            key, decrypted_string);

        std::cout << "Student Name: " << student_name << std::endl;
        std::cout << "Read File: " << file_name << std::endl;
        std::cout << "Encrypted To: " << encrypted_file_name << std::endl;
        std::cout << "Decrypted To: " << decrypted_file_name << std::endl;
        std::cout << "Encryption Key: " << key << std::endl;

        // Verify that the decrypted data matches the original.
        if (source_string == decrypted_string)
        {
            std::cout << "Verification: PASSED" << std::endl;
            std::cout << "Decrypted data matches the original data."
                << std::endl;
        }
        else
        {
            std::cerr << "Verification: FAILED" << std::endl;
            return 1;
        }
    }
    catch (const std::exception& error)
    {
        // Display any errors encountered during execution.
        std::cerr << "Error: " << error.what() << std::endl;
        return 1;
    }

    return 0;
}
