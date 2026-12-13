//В10. Сортировка вставками, Шейкерная сортровка, Быстрая сортировка  
import std;
#include "lab2.cpp"


stats insertion_sort(std::vector<int>& v) {
	LinkedList<int> list(v);
	return list.insertion_sort_list();
}


stats shaker_sort(std::vector<int>& v) {
	stats res;
	int r = 0;
	int l = v.size();
	int j = 0;
	while (r < l - 1) {
		if (j % 2 == 0) {
			bool swapped = false;
			for (int i = r; i < l - 1; ++i) {
				if (v[i] > v[i + 1]) {
					swapped = true;
					int value = v[i];
					res.add_copy();
					v[i] = v[i + 1];
					res.add_copy();
					v[i + 1] = value;
					res.add_copy();
				}
				res.add_comp();
			}
			if (!swapped) { break; }
			l--;
		}
		else {
			bool swapped = false;
			for (int i = l - 2; i >= r; --i) {
				if (v[i] > v[i + 1]) {
					swapped = true;
					int value = v[i];
					res.add_copy();
					v[i] = v[i + 1];
					res.add_copy();
					v[i + 1] = value;
					res.add_copy();
				}
				res.add_comp();
			}
			if (!swapped) { break; }
			r++;
		}
		j++;
	}
	return res;
}


int patrition(std::vector<int>& v, int left, int right, stats& res) {
	int pivot = v[left + (right-left)/2];  
	int l = left;
	int r = right;
	while (l <= r) {
		while (l <= right) {
			res.add_comp();
			if (v[l] >= pivot) break;
			l++;
		}

		while (r >= left) {
			res.add_comp();
			if (v[r] <= pivot) break;
			r--;
		}

		if (l <= r) {
			int value = v[l];
			res.add_copy();

			v[l] = v[r];
			res.add_copy();

			v[r] = value;
			res.add_copy();

			l++;
			r--;
		}
	}
	//std::cout << pivot << " " << l << " " << r << "\n";
	return r;
}

stats quick_sort(std::vector<int>& v, int left, int right) {
	stats res;

	if (left >= right) {
		return res;
	}
	int p = patrition(v, left, right, res);

	if (p < left) { //защищаем от бесконечной рекурсии если r ушло за левую границу массива чтобы далее функция не вызывала сама себя 
		return res;
	}

	stats a = quick_sort(v, left, p);
	stats b = quick_sort(v, p + 1, right);
	
	res.comparison_count += a.comparison_count + b.comparison_count;
	res.copy_count += a.copy_count + b.copy_count;

	return res;
}

stats quick_sort(std::vector<int>& v) {
	return quick_sort(v, 0, v.size() - 1);
}

int main() {
	/*
		std::vector<int> v = { 5, 4, 3, 2, 1 };
		//stats group_one = insertion_sort(v);
		//std::cout << group_one.comparison_count << " " << group_one.copy_count;

		//stats group_two = shaker_sort(v);
		//std::cout << group_two.comparison_count << " " << group_two.copy_count;

		stats group_three = quick_sort(v);
		std::cout << group_three.comparison_count << " " << group_three.copy_count << "\n";
		for (int i : v) {
			std::cout << i;
		}
	*/

	
		//int seed = 45; //фиксированное зерно 
		int seed = std::chrono::steady_clock::now().time_since_epoch().count(); //нефиксированное зерно 

		//генератор псевдослучайных чисел 
		std::mt19937 gen(seed);

		std::uniform_int_distribution<int> dist(1, 100);

		size_t comparison_count = 0;
		size_t copy_count = 0;
		for (int j = 0; j < 100; ++j) {
			std::vector<int> v;
			for (int i = 0; i < 50000; ++i) {
				v.push_back(dist(gen));
			}
			//std::cout << "old v" << "\n";
			//for (int i : v) {
			//	std::cout << i << " ";
			//}
			stats res = quick_sort(v);
			//std::cout << "sort v" << "\n";
			//for (int i : v) {
			//	std::cout << i << " ";
			//}
			comparison_count += res.comparison_count;
			copy_count += res.copy_count;
		}
		std::cout << "Average comparison count: " << comparison_count / 100 << "\n";
		std::cout << "Average copy count: " << copy_count / 100 << "\n";
	
		/////////////////////////
		std::vector<int> v;
		for (int i = 0; i < 50000; i++) {
			v.push_back(i);
		}
		stats res = quick_sort(v);

		std::cout << "Sort comparison count: " << res.comparison_count << "\n";
		std::cout << "Sort copy count: " << res.copy_count << "\n";

		/////////////////////////
		std::vector<int> v_back;
		for (int i = 50000; i > 0; i--) {
			v_back.push_back(i);
		}
		stats res_back = quick_sort(v_back);

		std::cout << "Reverse Sort comparison count: " << res_back.comparison_count << "\n";
		std::cout << "Reverse Sort copy count: " << res_back.copy_count << "\n";
	
}

