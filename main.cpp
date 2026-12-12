#include <cstdlib>
#include <ios>
#include <iostream>
#include <filesystem>
#include <limits>
#include <string>
#include <vector>
#include <fstream>

namespace fs = std::filesystem;

std::string wallpaper_path = "";
	const char* MONITOR = "DP-2";
	const char* WALLPAPER_DIR = "/home/g4lice/Pictures/Wallpapers";
	const char* FILE_PATH = "/home/g4lice/.config/hypr/hyprpaper.conf";
	const char* FIT_MODE = "cover";
	const char* SPLASH = "false";

struct Wallpaper {
	size_t idx;
	std::string name;
	std::string path;
};

void set_wallpaper(const std::string& path) {
	const std::string cmd = "hyprctl hyprpaper wallpaper \"DP-2, " + path + "\"";
	std::system(cmd.c_str());
}

void rewrite_file(const std::string& context, const std::string& file_path) {
	std::ofstream file(file_path, std::ios::trunc);
	file << context;
	file.close();
}


std::string get_context(const char* monitor, const char* fit_mode, const char* splash, const std::string& wallpaper_path) {
	return std::string(
			"wallpaper {\n\tmonitor = ") + monitor + "\n\tpath = " + wallpaper_path + "\n\tfit_mode = " 
		+ fit_mode + "\n}\nsplash = " + splash;
}

void run_cli(const std::vector<Wallpaper>& vec, const std::string& file_path) {
	while(1) {
		size_t last_idx = 0;
		for(const auto& entry : vec) {
			std::cout << entry.idx << "-)" << entry.name << "\n";
			last_idx = entry.idx + 1;
		}
		std::cout << last_idx << "-) Exit" << std::endl;	
		
		size_t c_idx;
		std::cout << "> ";

		if(!(std::cin >> c_idx)) {
			if(std::cin.eof()) return;
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		}

		if (c_idx > 0 && c_idx <= vec.size() + 1) {
			if(c_idx == last_idx) {
				exit(0);
			}
			std::string c_wall = vec[c_idx - 1].path;
			set_wallpaper(c_wall);
			wallpaper_path = c_wall;
			rewrite_file(get_context(MONITOR, FIT_MODE, SPLASH, wallpaper_path), file_path);
		}
	}
}

int main() {
	// idk how to parse the file and change only the value of "path", so im rewriting the file.
	//


	std::vector<Wallpaper> w_vec;

	for(size_t i = 1; const auto& entry : fs::directory_iterator(WALLPAPER_DIR)) {
		if(entry.is_directory()) {
			continue;
		}

		const std::string w_name = entry.path().filename().string();
		const std::string w_path = entry.path().string();

		w_vec.push_back(Wallpaper{i, w_name, w_path});

		++i;
	}
	run_cli(w_vec, FILE_PATH);
	return 0;
}


