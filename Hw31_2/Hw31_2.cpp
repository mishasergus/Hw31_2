#include <iostream>
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

std::string filetext;

bool is_line_exists(std::string line, std::string filename){
	std::fstream odj(filename, std::ios::in);
	if (odj.is_open()) {
		std::string file_line = "";
		while (std::getline(odj, file_line))
		{
			if (file_line == line) {
				odj.close();
				return true;
			}
		}
	}
	odj.close();
	return false;
}

void change_line_in_file(std::string old_line, std::string new_line, std::string filename){
	std::fstream odj(filename, std::ios::in);
	std::string filetext = "";
	if (odj.is_open()) {
		std::string file_line = "";
		while (std::getline(odj, file_line))
		{
			if (file_line == old_line) {
				filetext += new_line + '\n';
			}
			else {
				filetext += file_line + '\n';
			}
		}
	}
	odj.close();
	std::fstream odj_out(filename, std::ios::out);
	if (odj_out.is_open()) {
		odj_out << filetext;
	}
	odj_out.close();
}

void show(std::string filename){
	filetext = "";
	std::fstream odj(filename, std::ios::in);
	if (odj.is_open()) {
		std::string line = "";
		while (std::getline(odj, line))
		{
			filetext += line + '\n';
			std::cout << line << '\n';
		}
	}
	odj.close();
}

void reverse_show(std::string filename) {
	show(filename);
	for(int i = filetext.size() - 1; i >= 0; i--) {
		std::cout << filetext[i];
	}
	std::cout << '\n';
}

int main()
{
	std::string path;
	std::cout << "Enter a directory path: \n";
	std::cin >> path;	

	for (char var : path)
	{
		std::cout << var << " | ";
	}
	std::cout << '\n';

	std::fstream odj(path, std::ios::in);
	if (odj.is_open()) {
		std::string line = "";
		while (std::getline(odj, line))
		{
			filetext += line + '\n';
		}
	}
	odj.close();
	std::cout << filetext;

	show(path);
	reverse_show(path);
	std::cout << is_line_exists("qw", path) << '\n';
	change_line_in_file("erty", "WWWWWW", path);
}
