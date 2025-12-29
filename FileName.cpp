#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <vector>
#include <cstdint>
#include <ctime>
#include <thread>

#include <fstream>
#include <string>

#include <sstream>

#include <conio.h>

struct Mapment {
	std::int16_t No = -1;
	std::vector<std::int16_t> Map;
	std::intmax_t Width = -1;
	std::intmax_t Height = -1;
};

struct xy{
	std::intmax_t x = 0;
	std::intmax_t y = 0;

};

std::string Sig = "Happy XRiss Mus!";

Mapment CreateFirst(std::intmax_t w, std::intmax_t h) {
	Mapment M;

	M.Width = w;
	M.Height = h;
	M.Map.resize(w * h);
	M.No = 1;

	return M;
}
Mapment AskCreateFirst(std::intmax_t w, std::intmax_t h) {
	Mapment M;

	std::cout << "Set Width x Height!" << std::endl;
	std::cin >> w;
	std::cin >> h;


	M.Width = w;
	M.Height = h;
	M.Map.resize(w * h);
	M.No = 1;

	return M;
}
void Show(const Mapment& M,std::ostream& os = std::cout) {
	for (std::size_t i = 0; i < M.Map.size(); i++) {
		if (i%M.Width == 0) { os << '*'; }
		if (M.Map[i] == 0) {
			os << ' ';
		}
		else {
			os << M.Map[i];
		}
		if (i % M.Width == M.Width - 1) {
			os << '*';
			os << '\n';
		}
	}
	os << std::endl;
}

void Show(const Mapment& M,xy P,std::ostream& os = std::cout) {
	for (std::size_t i = 0; i < M.Map.size(); i++) {
		if (i%M.Width == 0) { os << '*'; }
		if (i % M.Width == P.x && i / M.Width == P.y) {
				os << '@';
		}

		else {
			if (M.Map[i] == 0) {
				os << ' ';
			}
			else {
				os << M.Map[i];
			}
		}

		if (i % M.Width == M.Width - 1) {
			os << '*';
			os << '\n';
		}
	}
	os << std::endl;
}

int KeyIn() {
	if (_kbhit()) {
		return _getch();
	}

	return -1;
}

Mapment& AskEdit(Mapment& Map) {

	std::cout << Map.Width << 'x' << Map.Height << std::endl;
	std::cout << "Map no:" << Map.No << std::endl;

	char ch = 0;
	std::cout << "is set:";
	std::cin >> ch;
	if (ch == 'n') {
		exit(-1);
	}

	xy T;
	std::cout << "set X:";
	std::cin >> T.x;
	
	std::cout << "set Y:";
	std::cin >> T.y;

	std::int16_t N;
	std::cout << "set Number:";
	std::cin >> N;

	Map.Map[T.y * Map.Width + T.x] = N;

	return Map;
}
void Edit(Mapment& M,xy P) {
	//if (KeyIn() == ' ') {
		std::cout << "Number?";
		std::cin >> M.Map[P.y * M.Width + P.x];
	//}

	return;
}
bool Save(const char* Fname,Mapment& m) {

	std::ofstream ofs(Fname);

	ofs << Sig<<'\n' << std::endl;
	ofs << m.Width << 'x' << m.Height << ':' << m.No << '\n' << std::endl;

	for (std::size_t i = 0; i < m.Map.size(); i++) {
		ofs << m.Map[i] << ',';
	}

	return true;

}
Mapment Load(const char* Fname) {

	std::ifstream ifs(Fname);
	Mapment m;

	std::string s;
	char ch = 0;

	ifs >>s;
	ifs >>s;
	ifs >>s;

	ifs >> m.Width >> ch >> m.Height >> ch >> m.No >> ch;

	for (std::size_t i = 0; i < m.Width*m.Height; i++) {
		std::int16_t N;
		ifs >> N >> ch;
		m.Map.push_back(N);
	}

	return m;

}
xy Move(Mapment& M,const xy& XY) {

	int k = KeyIn();
	xy T =  XY;
	static std::int16_t N = 0;
	if (k == 'd'){T.x++; }
	if (k == 'a'){T.x--; }
	if (k == 'w'){T.y--; }
	if (k == 's'){T.y++; }
	if (k == 'L') {
		char ch[128]{};
		std::string str =_itoa(M.No,ch,10);
		str += ".csvmap";

		Mapment Map =  Load(str.c_str());
		Show(Map);

		std::cout << "Now Is Good?" << std::endl;
		char cha = 0;
		std::cin >> cha;
		if (cha == 'y') {
			M = Map;
		}
	}
	if (k == 'S'){
		char ch[128]{};
		std::string str =_itoa(M.No,ch,10);

		str += ".csvmap";
			
		if (Save(str.c_str(), M) == true) {
			std::cout << "it saved." << std::endl;
		}
	}
	if (k == ';') { N++; std::cout << N << std::endl; }
	if (k == '-') { N--; std::cout << N << std::endl; }

	//if (k == ' ') { Edit(M, T); }
	if (k == ' ') { M.Map[XY.y * M.Width + XY.x]=N; }
	if (k == 27) { exit(-1); }
	if (k == 'q') { M = AskEdit(M); }


	if (T.x < 0) { return XY; }
	if (T.y < 0) { return XY; }
	if (T.x >= M.Width) { return XY; }
	if (T.y >= M.Height) { return XY; }
	
	return T;
}



bool milliWait(std::chrono::milliseconds m) {
	std::this_thread::sleep_for(m);
	return true;
}

bool Wait(std::clock_t c) {

	c += std::clock();

	do {} while (std::clock()< c);

	return true;
}



//#define CrearScreen std::cout<<"\\033:[j"<<std::endl;
#define CrearScreen system("cls");

int main() {
	Mapment M = AskCreateFirst(16, 16);
	xy P{};
	std::intmax_t C = 0;
	do {
		CrearScreen;
		Show(M,P);
		P = Move(M, P);
		// 
		//M=AskEdit(M);
		//Edit(M, P);
		
		milliWait(std::chrono::seconds(1)/3);
		//Wait(CLOCKS_PER_SEC/3);
		//system("cls");

		std::cout << C++ << std::endl;

	} while (KeyIn() != 27);
}