#include <iostream>
#include <fstream>
#include <filesystem>

using namespace std;
namespace fs = std::filesystem;

// 1. Create File
void createFile(const string& filename, const string& content) {
    ofstream file(filename);
    if (!file) {
        cerr << "Error creating file: " << filename << '\n';
        return;
    }
    file << content;
    cout << "File '" << filename << "' created successfully.\n";
}

// 2. Delete File
void deleteFile(const string& filename) {
    error_code ec;
    if (fs::remove(filename, ec)) {
        cout << "File '" << filename << "' deleted successfully.\n";
    } else {
        cerr << "Error deleting file: " << ec.message() << '\n';
    }
}

// 3. Copy File
void copyFile(const string& src, const string& dest) {
    error_code ec;
    fs::copy_file(src, dest, fs::copy_options::overwrite_existing, ec);
    if (ec) {
        cerr << "Error copying file: " << ec.message() << '\n';
    } else {
        cout << "File copied from '" << src << "' to '" << dest << "' successfully.\n";
    }
}

// 4. Move File
void moveFile(const string& src, const string& dest) {
    error_code ec;
    fs::rename(src, dest, ec);
    if (ec) {
        cerr << "Error moving file: " << ec.message() << '\n';
    } else {
        cout << "File moved from '" << src << "' to '" << dest << "' successfully.\n";
    }
}

int main() {
    string file1 = "test_file.txt";
    string file2 = "copied_file.txt";
    string file3 = "moved_file.txt";

    cout << "--- 1. Creating File ---\n";
    createFile(file1, "Hello! C++ filesystem makes file management simple.\n");

    cout << "\n--- 2. Copying File ---\n";
    copyFile(file1, file2);

    cout << "\n--- 3. Moving File ---\n";
    moveFile(file2, file3);

    cout << "\n--- 4. Deleting Files ---\n";
    deleteFile(file1);
    deleteFile(file3);

    return 0;
}
