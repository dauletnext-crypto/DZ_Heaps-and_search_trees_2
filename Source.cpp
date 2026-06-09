#include <iostream>
#include <cmath>
#include <string>

void print_source_array(const int* arr, int size) {
    std::cout << "Source array: ";
    for (int i = 0; i < size; ++i) {
        std::cout << arr[i] << (i == size - 1 ? "" : " ");
    }
    std::cout << "\n";
}

void print_node(const int* arr, int size, int i) {
    int level = static_cast<int>(std::log2(i + 1));
    if (i == 0) {
        std::cout << level << " root " << arr[i];
    }
    else {
        int parent_index = (i - 1) / 2;
        if (i % 2 != 0) {
            std::cout << level << " left(" << arr[parent_index] << ") " << arr[i];
        }
        else {
            std::cout << level << " right(" << arr[parent_index] << ") " << arr[i];
        }
    }
}

void print_pyramid(const int* arr, int size) {
    if (size <= 0 || arr == nullptr) return;
    std::cout << "Pyramid:\n";
    for (int i = 0; i < size; ++i) {
        print_node(arr, size, i);
        std::cout << "\n";
    }
}

void interactive_pyramid(const int* arr, int size) {
    if (size <= 0 || arr == nullptr) return;

    int current_index = 0;
    std::string command;

    while (true) {
        std::cout << "You are here: ";
        print_node(arr, size, current_index);
        std::cout << "\nEnter command: ";
        std::cin >> command;

        if (command == "exit") {
            break;
        }
        else if (command == "up") {
            if (current_index == 0) {
                std::cout << "Error! Missing parent\n";
            }
            else {
                current_index = (current_index - 1) / 2;
                std::cout << "Ok\n";
            }
        }
        else if (command == "left") {
            int left_child = 2 * current_index + 1;
            if (left_child >= size) {
                std::cout << "Error! Missing left child\n";
            }
            else {
                current_index = left_child;
                std::cout << "Ok\n";
            }
        }
        else if (command == "right") {
            int right_child = 2 * current_index + 2;
            if (right_child >= size) {
                std::cout << "Error! Missing right child\n";
            }
            else {
                current_index = right_child;
                std::cout << "Ok\n";
            }
        }
        else {
            std::cout << "Error! Unknown command. Available commands: up, left, right, exit.\n";
        }
    }
}

int main() {
    int arr[] = { 1, 3, 6, 5, 9, 8 };
    // int arr[] = {94, 67, 18, 44, 55, 12, 6, 42};
    // int arr[] = {16, 11, 9, 10, 5, 6, 8, 1, 2, 4};

    int size = sizeof(arr) / sizeof(arr[0]);

    print_source_array(arr, size);
    print_pyramid(arr, size);
    interactive_pyramid(arr, size);

    return 0;
}
