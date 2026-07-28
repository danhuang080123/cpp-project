// io_examples.cpp
// 演示 C++20 中常见的读写方式，排除 scanf/printf/cout/cin，使用文件流、字符串流、filesystem 等

#include <filesystem>   // 文件和路径操作
#include <fstream>      // std::ifstream, std::ofstream, std::fstream
#include <iostream>     // 仅用于错误输出和演示结果
#include <iterator>     // std::istreambuf_iterator, std::ostreambuf_iterator
#include <sstream>      // std::istringstream, std::ostringstream
#include <string>       // std::string
#include <vector>       // std::vector

namespace fs = std::filesystem;

int main() {
    // 1. std::filesystem::path + 文件/目录检查
    fs::path dir = "data";
    fs::create_directories(dir); // 创建目录，如果已经存在则忽略

    fs::path text_file = dir / "example.txt";
    fs::path binary_file = dir / "example.bin";

    // 2. std::ofstream 写文本文件（覆盖模式）
    {
        std::ofstream ofs(text_file, std::ios::out | std::ios::trunc);
        if (!ofs) {
            std::cerr << "无法创建文本文件: " << text_file << "\n";
            return 1;
        }
        ofs << "第一行文本\n";
        ofs << "第二行, 带逗号和空格\n";
        ofs << 123 << '\n';
        // ofs 在作用域结束时自动关闭
    }

    // 3. std::ifstream 逐行读取文本文件
    {
        std::ifstream ifs(text_file, std::ios::in);
        if (!ifs) {
            std::cerr << "无法打开文本文件: " << text_file << "\n";
            return 1;
        }

        std::string line;
        while (std::getline(ifs, line)) { // 逐行读取
            std::cout << "read line: " << line << "\n";
        }
        // ifs 自动关闭
    }

    // 4. std::istringstream 从内存字符串读取
    {
        std::string data = "10 20 30\nhello world";
        std::istringstream iss(data);

        int a, b, c;
        iss >> a >> b >> c; // 从字符串流中读取整数
        std::cout << "parsed ints: " << a << ", " << b << ", " << c << "\n";

        std::string rest;
        std::getline(iss, rest);
        std::cout << "remaining text:" << rest << "\n";
    }

    // 5. std::ostringstream 将数据格式化到字符串
    {
        std::ostringstream oss;
        oss << "value=" << 3.1415 << ", status=" << true;
        std::string formatted = oss.str();
        std::cout << "formatted string: " << formatted << "\n";
    }

    // 6. 二进制写入和读取（std::ofstream::write / std::ifstream::read）
    {
        std::vector<std::uint32_t> values = {0x12345678u, 0x90ABCDEFu};
        std::ofstream ofs(binary_file, std::ios::binary | std::ios::out | std::ios::trunc);
        if (!ofs) {
            std::cerr << "无法创建二进制文件: " << binary_file << "\n";
            return 1;
        }
        ofs.write(reinterpret_cast<const char*>(values.data()), values.size() * sizeof(values[0]));
    }

    {
        std::ifstream ifs(binary_file, std::ios::binary | std::ios::in);
        if (!ifs) {
            std::cerr << "无法打开二进制文件: " << binary_file << "\n";
            return 1;
        }

        std::vector<std::uint32_t> buffer(2);
        ifs.read(reinterpret_cast<char*>(buffer.data()), buffer.size() * sizeof(buffer[0]));
        std::cout << "binary read:";
        for (std::uint32_t v : buffer) {
            std::cout << " 0x" << std::hex << v;
        }
        std::cout << std::dec << "\n";
    }

    // 7. 使用流迭代器从文件拷贝到字符串
    {
        std::ifstream ifs(text_file, std::ios::binary);
        if (!ifs) {
            std::cerr << "无法打开文本文件进行迭代读取: " << text_file << "\n";
            return 1;
        }
        std::string content((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
        std::cout << "entire file content size=" << content.size() << "\n";
    }

    // 8. 使用 std::fstream 读写同一个文件
    {
        fs::path mixed_file = dir / "mixed.txt";
        std::fstream fs_file(mixed_file, std::ios::in | std::ios::out | std::ios::trunc);
        if (!fs_file) {
            std::cerr << "无法创建混合读写文件: " << mixed_file << "\n";
            return 1;
        }

        fs_file << "line1\n";
        fs_file << "line2\n";
        fs_file.flush(); // 确保写入磁盘

        fs_file.seekg(0); // 将读取位置移动到文件开头
        std::string line;
        while (std::getline(fs_file, line)) {
            std::cout << "mixed file: " << line << "\n";
        }
    }

    return 0;
}
