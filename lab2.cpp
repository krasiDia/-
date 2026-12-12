import std;

template <typename T>
struct Node {
	T value{};
	Node<T>* next;
	Node<T>* prev;

	Node(T value) : value(value), next(nullptr), prev(nullptr) {};
	Node(T value, Node<T>* nxt, Node<T>* prv) : value(value), next(nxt), prev(prv) {};
};

struct stats {
	size_t comparison_count = 0;
	size_t copy_count = 0;
	stats() = default;
	void add_comp() {
		comparison_count++;
	}
	void add_copy() {
		copy_count++;
	}
};

template <typename T>
class LinkedList {
	private: 
		Node<T>* head = nullptr;
		size_t listSize = 0;
	public:
		LinkedList() = default;
		LinkedList(std::initializer_list<T> values) {
			if (values.empty()) {
				return;
			}
			if (values.size() == 1) {
				head = new Node<T>(*values.begin());
				listSize = 1;
				return;
			}
			head = new Node<T>(*values.begin());
			listSize++;
			Node<T>* tmp = head;

			bool count = true;
			for (const T& value : values) {
				if (count) {
					count = false;
					continue;
				}
				Node<T>* newTmp = new Node<T>(value);
				tmp->next = newTmp;
				newTmp->prev = tmp;

				tmp = tmp->next;
				listSize++;
			}
		}
		LinkedList(const std::vector<int>& arr) {
			if (arr.empty()) {
				return;
			}
			if (arr.size() == 1) {
				head = new Node<T>(arr[0]);
				listSize = 1;
				return;
			}
			head = new Node<T>(arr[0]);
			listSize++;
			Node<T>* tmp = head;

			bool count = true;
			for (const T& value : arr) {
				if (count) {
					count = false;
					continue;
				}
				Node<T>* newTmp = new Node<T>(value);
				tmp->next = newTmp;
				newTmp->prev = tmp;

				tmp = tmp->next;
				listSize++;
			}
		}
		LinkedList(const LinkedList<T>& other) {
			listSize = other.listSize;
			if (!other.head) return;

			Node<T>* tmpOther = other.head;

			head = new Node<T>(tmpOther->value);
			Node<T>* tmp = head;

			tmpOther = tmpOther->next;

			while (tmpOther) {
				Node<T>* newElement = new Node<T>(tmpOther->value);

				tmp->next = newElement;
				newElement->prev = tmp;

				tmp = newElement;
				tmpOther = tmpOther->next;
			}
		}
		LinkedList(int n, int top, int bottom) {
			//int seed = 45; //фиксированное зерно 
			int seed = std::chrono::steady_clock::now().time_since_epoch().count(); //нефиксированное зерно 

			//генератор псевдослучайных чисел 
			std::mt19937 gen(seed);

			if constexpr (std::is_integral_v<T>) {
				//равномерное распределение
				std::uniform_int_distribution<int> dist(top, bottom);
				for (int i = 0; i < n; i++) {
					push_tail(dist(gen));
				}
			}

			else if constexpr (std::is_floating_point_v<T>) {
				std::uniform_real_distribution<T> dist(
					static_cast<T>(top),
					static_cast<T>(bottom)
				);

				for (int i = 0; i < n; ++i) {
					push_tail(dist(gen));
				}
			}
			else if constexpr (std::is_same_v<T, std::complex<float>>) {
				std::uniform_real_distribution<float> dist(
					static_cast<float>(top),
					static_cast<float>(bottom)
				);

				for (int i = 0; i < n; ++i) {
					T value(dist(gen), dist(gen));
					push_tail(value);
				}
			}
			else if constexpr (std::is_same_v < T, std::complex<double>>) {
				std::uniform_real_distribution<double> dist(
					static_cast<double>(top),
					static_cast<double>(bottom)
				);

				for (int i = 0; i < n; ++i) {
					T value(dist(gen), dist(gen));
					push_tail(value);
				}
			}
		}

		stats insertion_sort_list() {
			stats res;
			if (!head) { return res; }
			Node<T>* tmp = head->next;
			while (tmp) {
				T value = tmp->value;
				res.add_copy();
				Node<T>* tmp_prev = tmp->prev;

				while (tmp_prev && value < tmp_prev->value) {
					tmp_prev->next->value = tmp_prev->value;
					res.add_copy();
					tmp_prev = tmp_prev->prev;
					res.add_comp();
				}
				res.add_comp();

				if (tmp_prev) {
					tmp_prev->next->value = value;
					res.add_copy();
				}
				else {
					head->value = value;
					res.add_copy();
				}
				tmp = tmp->next;
			}
			return res;
		}

		LinkedList& push_tail(T value) {
			Node<T>* tmp = head;
			Node<T>* newEl = new Node<T>(value);
			if (!head) {
				head = newEl;
				listSize++;
				return *this;
			}
			while (tmp->next) {
				tmp = tmp->next;
			}
			tmp->next = newEl;
			newEl->prev = tmp;
			listSize++;
			return *this;
		}


		LinkedList& push_tail(LinkedList other) {
			if (!other.head) {
				return *this;
			}

			Node<T>* tmpOther = other.head;

			while (tmpOther) {
				push_tail(tmpOther->value);
				tmpOther = tmpOther->next;
			}

			return *this;
		}

		LinkedList& push_head(T value) {
			Node<T>* newEl = new Node<T>(value);

			if (!head) {
				head = newEl;
				listSize++;
				return *this;
			}
			
			head->prev = newEl;
			newEl->next = head;

			head = newEl; 
			listSize++;
			return *this;
		}

		LinkedList& push_head(LinkedList other) {
			if (!other.head) {
				return *this;
			}

			other.reverse();

			Node<T>* tmp = other.head;

			while (tmp) {
				push_head(tmp->value);
				tmp = tmp->next;
			}

			return *this;
		}

		LinkedList& pop_head() {
			if (!head) { return *this; }
			if (!head->next) {
				delete head;
				head = nullptr;
				listSize--;
				return *this;
			}
			Node<T>* tmp = head;
			head = head->next;

			if (head) {
				head->prev = nullptr;
			}

			delete tmp;
			listSize--;
			return *this;
		}

		LinkedList& pop_tail() {
			if (!head) { return *this; }
			if (!head->next) {
				delete head;
				head = nullptr;
				listSize--;
				return *this;
			}
			Node<T>* tmp = head;
			while (tmp && tmp->next && tmp->next->next) {
				tmp = tmp->next;
			}
			Node<T>* tail = tmp->next;
			tmp->next = nullptr;
			delete tail;
			listSize--;
			return *this;
		}

		LinkedList& delete_node(T value) {
			Node<T>* tmp = head;

			while (tmp) {
				Node<T>* next = tmp->next;

				if (tmp->value == value) {
					if (tmp->prev) {
						tmp->prev->next = tmp->next;
					}
					else {
						head = tmp->next; 
					}

					if (tmp->next) {
						tmp->next->prev = tmp->prev;
					}

					delete tmp;
					listSize--;
				}

				tmp = next;
			}

			return *this;
		}

		friend std::ostream& operator<<(std::ostream& os, const LinkedList& m) {
			Node<T>* tmp = m.head;
			int count = 0;
			while (tmp) {
				count++;
				//if (count % 3 == 0) {
				//	os << tmp->value << " ";
				//}
				//else {
				//	os << tmp->value << "";
				//}
				os << tmp->value << " ";
				tmp = tmp->next;
			}
			return os;
		}

		LinkedList& operator=(LinkedList other) {
			std::swap(head, other.head);
			std::swap(listSize, other.listSize);
			return *this;
		}


		const T& operator[](size_t index) const {
			if (index >= listSize || index < 0) {
				throw std::runtime_error("Incorrect index");
			}
			Node<T>* tmp = head;
			size_t count = 0;
			while (tmp) {
				if (count == index) {
					return (tmp->value);
				}
				tmp = tmp->next;
				count++;
			}
		}

		T& operator[](size_t index) {
			if (index >= listSize || index < 0) {
				throw std::runtime_error("Incorrect index");
			}
			Node<T>* tmp = head;
			size_t count = 0;
			while (tmp) {
				if (count == index) {
					return (tmp->value);
				}
				tmp = tmp->next;
				count++;
			}
		}

		~LinkedList() {
			while (head) {
				Node<T>* tmp = head;
				head = head->next;
				delete tmp;
			}
		}

		int size() const{
			Node<T>* tmp = head;
			int count = 0;
			while (tmp) {
				tmp = tmp->next;
				count++;
			}
			return count;
		}


		LinkedList& reverse() {
			Node<T>* tmp = head;
			Node<T>* new_head = nullptr;

			while (tmp) {
				Node<T>* next = tmp->next; 

				std::swap(tmp->next, tmp->prev); 

				new_head = tmp; 
				tmp = next; 
			}

			head = new_head;
			return *this;
		}


		LinkedList operator+(LinkedList<int>& B) {
			if ((*this).size() < B.size()) {
				while ((*this).size() < B.size()) {
					(*this).push_head(0);
				}
			}
			if ((*this).size() > B.size()) {
				while ((*this).size() > B.size()) {
					B.push_head(0);
				}
			}
			LinkedList<int> res;
			int surplus = 0;
			for (int i = B.size() - 1; i > -1 ; --i) {
				int summand = ((*this)[i] + B[i] + surplus) % 10;
				surplus = ((*this)[i] + B[i] + surplus) / 10;
				res.push_tail(summand);
			}
			res.push_tail(surplus);
			return res.reverse();
		}

		LinkedList operator*(const LinkedList<int>& B) {
			LinkedList<int> res;
			for (int i = B.size() - 1; i > -1; --i) {
				int surplus = 0;
				LinkedList<int> resSummand;
				for (int j = B.size() - 1; j > -1; --j) {
					int summand = (((*this)[j] * B[i]) + surplus) % 10;
					surplus = (((*this)[j] * B[i]) + surplus) / 10;
					resSummand.push_tail(summand);
				}
				resSummand.push_tail(surplus);

				for (int k = 0; k < (B.size() - 1) - i; ++k) {
					resSummand.push_head(0);
				}
				res = res + resSummand.reverse();
			}
			return res;
		}



};

//int main() {
//
//	//2. Сложить и умножить два числа, представленных в виде списков.
//	// Числа не содержат ведущих нулей, кроме самого числа 0. 
//	// Проверить ответ на числах, превышающих максимальное значение int.
//	// Реализовать оператор вывода на печать так, чтобы он демонстрировал корректность выполненных операций.
//
//	try {
//		LinkedList<int> A1({ 1, 2, 9, 4 });
//		LinkedList<int> B1({ 8, 7, 0, 6 });
//		LinkedList<int> C1 = A1 + B1;
//		LinkedList<int> D1 = A1 * B1;
//		std::cout << C1;
//		std::cout << "\n";
//		std::cout << D1;
//		std::cout << "\n_______\n";
//		LinkedList<int> A({ 1, 2, 3 });
//		LinkedList<int> B(4, 1, 10);
//		LinkedList<int> C(A);
//		LinkedList<int> D;
//		D = B;
//		D.push_tail(174).push_tail(A).push_head(123);
//		A.push_head(B).pop_tail();
//		C.pop_head().push_tail(4).delete_node(2);
//		std::cout << B << "\n" << D << "\n" << A << "\n" << C;
//	}
//	catch (const std::exception& e) {
//		std::cerr << e.what();
//	}
//}