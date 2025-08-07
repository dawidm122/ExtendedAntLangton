#pragma once

#include <iostream>
#include <algorithm>
#include <memory>
#include <initializer_list>
#include <stdexcept>

template<typename T>
class Table {
public:

	Table() : Table(0) {}

	Table(int size) : _size(size), _values(new T[size]) {}

	Table(int size, T val) : _size(size), _values(new T[size]) {
		std::fill(_values, _values + size, val);
	}

	Table(std::initializer_list<T>& init) :
		_size(init.size()),
		_values(new T[init.size()]) {
		std::copy(init.begin(), init.end(), _values);
	}

	~Table() { delete[] _values; }

	T& operator[](int index) {
		if (index < 0 || index >= _size) {
			throw std::out_of_range("Index out of bounds");
		}
		return _values[index];
	}

	int getSize() const { return _size; }

	void push_back(const T& val) {

		/* utworzenie nowej tablicy z elementem o jeden wiekszym*/
		T* new_array = new T[_size + 1];

		/* kopiowanie wartosci do nowej tablicy*/
		std::copy(_values, _values + _size, new_array);

		delete[] _values; // usuniecie starej tablicy

		_values = new_array; // przypisanie do pola nowej tablicy

		/* ustawienie nowego elementu na koniec */
		_values[_size] = val;

		/* inkrementacja _size */
		_size++;
	}

	void pop_back() {
		if (this->getSize() != 0) {
			/* utworzenie nowej tablicy z elementem o jeden mniejszy */
			T* new_array = new T[_size - 1];

			/* kopiowanie wartosci do nowej tablicy*/
			std::copy(_values, _values + _size - 1, new_array);

			delete[] _values; // usuniecie starej tablicy

			_values = new_array; // przypisanie do pola nowej tablicy

			/* dekrementacja _size */
			_size--;
		}
	}

	void clearValues() {
		T* new_values = new T[0];
		delete[] _values;
		_values = new_values;
		_size = 0;
	}

	void changeSize(int new_size, T& val) {
		T* new_tab = new T[new_size];
		if (new_size > _size) {
			std::copy(_values, _values + _size, new_tab);
			std::fill(new_tab + _size, new_tab + new_size, val);
			delete[] _values;
			_values = new_tab;
			_size = new_size;
		}
		else {
			std::copy(_values, _values + new_size, new_tab);
			std::fill(new_tab + _size, new_tab + new_size, val);
			delete[] _values;
			_values = new_tab;
			_size = new_size;
		}
	}

	void changeSize(int new_size) {
		T* new_tab = new T[new_size];
		std::copy(_values, _values + new_size, new_tab);
		delete[] _values;
		_values = new_tab;
		_size = new_size;
	}

	T* begin() { return _values; }

	const T* begin() const { return _values; }

	void setSize(int newSize) { _size = newSize; }

	void swapTable(std::shared_ptr<Table<T>>& otherTab) {
		// Wymiana wskaŸników do tablic
		T* tmp_values = _values;
		T* tmp_otherValues = otherTab->_values;

		// Wymiana rozmiarów
		int tmp_size = _size;
		_size = otherTab->_size;
		otherTab->_size = tmp_size;

		// Wymiana tablic
		_values = tmp_otherValues;
		otherTab->_values = tmp_values;
	}

	void erase(T* start) {
		auto tmp_values = new T[--_size];
		auto index = int(start - _values);
		std::copy(_values, _values + index, tmp_values);
		std::copy(_values + index + 1, _values + _size + 1, tmp_values + index);
		delete[] _values;
		_values = tmp_values;
	}

	void insertVal(T* point, T& val) {
		auto tmp_values = new T[_size + 1];
		auto index = int(point - _values);
		for (auto i = 0; i < _size + 1; ++i) {
			if (i < index) { tmp_values[i] = _values[i]; }
			else if (i == index) { tmp_values[i] = val; }
			else { tmp_values[i] = _values[i - 1]; }
		}
		delete[] _values;
		_values = tmp_values;
		_size++;
	}

	void alocateMemory(int size) {
		auto new_values = new T[size + _size];
		std::copy(_values, _values + _size, new_values);
		delete[] _values;
		_values = new_values;
		_size += size;
	}

	void freeUnusedMemory() {
		T* new_values = new T[_size];
		std::copy(_values, _values + _size, new_values);
		delete[] _values;
		_values = new_values;
	}

	T* end() { return _values + _size; }
	const T* end() const { return _values + _size; }

private:
	T* _values;  // WskaŸnik na tablicê
	int _size;  // Rozmiar tablicy
};

template<typename T>
class Vector {
public:
	Vector() : Vector(0) {}
	Vector(int size) :
		_tab(std::make_shared<Table<T>>(size)) {}
	Vector(int size, T val) :
		_tab(std::make_shared<Table<T>>(size, val)) {
	}

	Vector(std::initializer_list<T> init) : _tab(std::make_shared<Table<T>>(init)) {}

	T& operator[](int index) const {
		if (index >= _tab->getSize() || index < 0) { throw std::out_of_range("Index out of bounds"); }
		return (*_tab)[index];
	}
	bool empty() const { return _tab->getSize() == 0; }
	int size() const { return _tab->getSize(); }
	void push_back(const T& val) { _tab->push_back(val); }
	void pop_back() { _tab->pop_back(); }
	T& back() { return (*_tab)[_tab->getSize() - 1]; }
	T& at(int index) {
		try {
			if (index < 0 || index >= _tab->getSize()) {
				throw std::out_of_range("Indeks poza zakresem tablicy");
			}
		}
		catch (const std::out_of_range& e) { std::cout << e.what(); }
		return (*_tab)[index];
	}
	void clear() { _tab->clearValues(); }
	void resize(int new_size, T val) { _tab->changeSize(new_size, val); }
	void resize(int new_size) { _tab->changeSize(new_size); }
	const T* begin() const { return _tab->begin(); }
	T* begin() { return _tab->begin(); }
	//const T* begin() { return _tab->begin(); }
	std::shared_ptr<Table<T>>& getTab() { return _tab; }
	void swap(Vector<T>& otherVec) { _tab->swapTable(otherVec.getTab()); }
	void erase(T* start) { _tab->erase(start); }
	void insert(T* point, T val) { _tab->insertVal(point, val); }
	void reserve(int size) { _tab->alocateMemory(size); }
	int capacity() { return _tab->getSize(); }
	void shrink_to_fit() { _tab->freeUnusedMemory(); }
	T* end() { return _tab->begin() + _tab->getSize(); }
	const T* end() const { return _tab->begin() + _tab->getSize(); }
private:
	std::shared_ptr<Table<T>> _tab;
};