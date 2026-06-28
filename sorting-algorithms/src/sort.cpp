#include "sort.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>

void selection_sort(std::vector<int>::iterator begin,
                    std::vector<int>::iterator end) {

for (auto it = begin; it != end; ++it) {
auto mine = std::min_element(it, end);
  std::swap(*it, *mine);
}

}

void insertion_sort(std::vector<int>::iterator begin,
                    std::vector<int>::iterator end) {

  //Assume the first element is sorted
  //loop from the second element to the end
  for (auto it = (begin + 1); it != end; ++it) {

    //save a value of current element to be inserted into the right position in sorted array
    int key = *(it);

    //consider the element left to current number
    auto it_left = it - 1;

    //the loop shifts all the greater numbers to the right
    //the loop keeps going until we find the right spot for our key
    while (it_left >= begin && *it_left > key){
        *(it_left + 1) = *it_left;
        --it_left;
    }
    //put the key into the right position
    *(it_left + 1) = key;
  }
}

//returns the final pivots position after partitioning
std::vector<int>::iterator partition(std::vector<int>::iterator begin1, std::vector<int>::iterator end1) {
  //select the last element as the pivot.
  auto pivot = *std::prev(end1);

  //points to position where the pivot after a loop should be moved to
  auto pivot_position = begin1;

  //iterate through the range, excluding the pivot
  for (auto j = begin1; j != std::prev(end1); ++j) {
    //look if a pivot is greater than the current iterator
    if (*j <= pivot){
      //swap them
      std::iter_swap(pivot_position, j);

      //increment the position for one to right
      ++pivot_position;
    }
  }

  //place the pivot in its correct sorted position
  std::iter_swap(pivot_position, std::prev(end1));

  //return the iterator to the pivot's final location
  return pivot_position;
}


void quicksort(std::vector<int>::iterator begin,
               std::vector<int>::iterator end) {
  //if the vector has zero or one element
  //it's already sorted
  if (std::distance(begin, end) <= 1) return;

    //divide the range in two subarrays
    auto pivot = partition(begin, end);

    //recursively sort the subarray to the left
    quicksort(begin, pivot);

    //and to the right of the pivot
    quicksort(std::next(pivot), end);

}

void merge(auto begin, auto middle, auto end) {
  std::vector<int>::iterator it_left = begin;
  std::vector<int>::iterator it_right = middle;
  std::vector<int> auxiliary_v;

  //compare elements on the left and right side
  //and merge them into united array
  while (it_left != middle && it_right != end) {
    if (*it_left <= *it_right) {
      auxiliary_v.push_back(*it_left);
      ++it_left;
    } else {
      auxiliary_v.push_back(*it_right);
      ++it_right;
    }
  }

  //at the end put remaining values from both sub-arrays
  while (it_left != middle) {
    auxiliary_v.push_back(*it_left);
    ++it_left;
  }
  while (it_right != end) {
    auxiliary_v.push_back(*it_right);
    ++it_right;
  }

  //copy auxiliary vector into permament array
  std::copy(auxiliary_v.begin(), auxiliary_v.end(), begin);
  }


void mergesort(std::vector<int>::iterator begin,
               std::vector<int>::iterator end) {
  //base case if the vector is sorted
  if (std::distance(begin, end)  <= 1) return;

  //determine middle of the vector to split it there
  auto dist = std::distance(begin, end) / 2;
  auto middle = std::next(begin, dist);

  //recursively split the vector on the left
  mergesort(begin, middle);

  //then split on the right
  mergesort(middle, end);

  //when the vector is split merge sub-arrays
  merge(begin, middle, end);
}

void merge_in(auto begin, auto middle, auto end) {
  std::vector<int>::iterator it_left = begin;
  std::vector<int>::iterator it_right = middle;

  while (it_left != middle && it_right != end) {
    //determine if there are elements in right sub_array
    //that are greater than in left one
    if (*it_right <= *it_left) {
      //it_right becomes the first element  of the range
      //between it_left and next it after it_right, so it is sorted
      std::rotate(it_left, it_right, std::next(it_right));
      ++it_left;
      ++middle;
      ++it_right;
    } else {
      ++it_left;
    }
  }
}

void mergesort_inplace(std::vector<int>::iterator begin,
                       std::vector<int>::iterator end){
  //base case if the vector is sorted
  if (std::distance(begin, end)  <= 1) return;

  //determine middle of the vector to split it there
  auto dist = std::distance(begin, end) / 2;
  auto middle = std::next(begin, dist);

  //recursively split the vector on the left
  mergesort_inplace(begin, middle);

  //then split on the right
  mergesort_inplace(middle, end);

  //when the vector is split merge sub-arrays
  merge_in(begin, middle, end);
}

//Heapsort using Standard c++ library
void heapsort(std::vector<int>::iterator begin,
              std::vector<int>::iterator end) {
  std::make_heap(begin, end);
  std::sort_heap(begin, end);
}

//Heapsort without using std::sort_heap()
void heapsort_explicit(std::vector<int>::iterator begin,
                       std::vector<int>::iterator end) {
  //the largest element is at begin
  std::make_heap(begin, end);

  //move the largest element to the end
  //decrement the iterator one to left from the end
  for (auto it1 = end; it1 != begin; --it1) {
    std::pop_heap(begin, it1);
  }
}

void bogosort(std::vector<int>::iterator begin,
              std::vector<int>::iterator end) {
  int i = 0;

  //loop to get an array sorted
  while (true) {
    i++;
    //shuffle iterators inside range randomly
    std::random_shuffle(begin, end);

    bool sorted = 1;

    //check if all elements in the array are sorted
    for (auto it = begin; it != std::prev(end); ++it) {
      if (*it > *std::next(it)) {
        sorted = 0;
        //if not break the for loop and set value sorted on zero
        break;
      }
    }
    //check if value sorted has been changed
    if (sorted){
      std::cout << "Total tries: " << i << std::endl;
      //break the while loop and thus the bogosort
      break;
    }
  }
}


