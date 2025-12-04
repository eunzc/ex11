#define _CRT_SECURE_NO_WARNINGS 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_NAME_LEN 50
#define MAX_LINE_LEN 200

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    char gender;
    int korean;
    int english;
    int math;
} Student;

typedef struct AVLNode {
    Student data;
    struct AVLNode* left;
    struct AVLNode* right;
    int height;
} AVLNode;

long long comparison_count = 0;

int get_max(int a, int b) {
    return (a > b) ? a : b;
}

int get_height(AVLNode* node) {
    return node ? node->height : 0;
}

int get_balance(AVLNode* node) {
    return node ? get_height(node->left) - get_height(node->right) : 0;
}

Student* load_students(const char* filename, int* out_count) {
    FILE* fp = fopen(filename, "r");
    if (!fp) {
        perror("파일 열기 실패");
        return NULL;
    }

    char line[MAX_LINE_LEN];
    int capacity = 10;
    int count = 0;
    Student* arr = (Student*)malloc(sizeof(Student) * capacity);

    if (!arr) {
        perror("메모리 할당 실패");
        fclose(fp);
        return NULL;
    }

    if (!fgets(line, sizeof(line), fp)) {
        free(arr);
        fclose(fp);
        return NULL;
    }

    while (fgets(line, sizeof(line), fp)) {
        if (count >= capacity) {
            capacity *= 2;
            Student* temp = (Student*)realloc(arr, sizeof(Student) * capacity);
            if (!temp) {
                perror("메모리 재할당 실패");
                free(arr);
                fclose(fp);
                return NULL;
            }
            arr = temp;
        }

        Student s;
        char* token = strtok(line, ",");
        if (!token) continue; 
        s.id = atoi(token);

        token = strtok(NULL, ",");
        if (token) {
            strncpy(s.name, token, MAX_NAME_LEN);
            s.name[MAX_NAME_LEN - 1] = '\0';
        }
        else {
            strcpy(s.name, "Unknown");
        }

        token = strtok(NULL, ",");
        s.gender = token ? token[0] : 'U';

        token = strtok(NULL, ",");
        s.korean = token ? atoi(token) : 0;

        token = strtok(NULL, ",");
        s.english = token ? atoi(token) : 0;

        token = strtok(NULL, ",");
        s.math = token ? atoi(token) : 0;

        arr[count++] = s;
    }

    fclose(fp);
    *out_count = count;
    return arr;
}

void unsorted_insert(Student** arr, int* count, Student s) {
    Student* temp = (Student*)realloc(*arr, sizeof(Student) * (*count + 1));
    if (!temp) {
        perror("unsorted_insert 재할당 실패");
        return;
    }
    *arr = temp;
    (*arr)[*count] = s;
    (*count)++;
}

int unsorted_search(Student* arr, int count, int id) {
    comparison_count = 0;
    for (int i = 0; i < count; i++) {
        comparison_count++;
        if (arr[i].id == id) {
            return i;
        }
    }
    return -1;
}

void unsorted_delete(Student** arr, int* count, int id) {
    int idx = unsorted_search(*arr, *count, id);
    if (idx != -1) {
        for (int i = idx; i < *count - 1; i++) {
            (*arr)[i] = (*arr)[i + 1];
        }
        (*count)--;

        if (*count > 0) {
            Student* temp = (Student*)realloc(*arr, sizeof(Student) * (*count));
            if (temp) {
                *arr = temp;
            }
        }
    }
}

void sorted_insert(Student** arr, int* count, Student s) {
    comparison_count = 0;
    Student* temp = (Student*)realloc(*arr, sizeof(Student) * (*count + 1));
    if (!temp) {
        perror("sorted_insert 재할당 실패");
        return;
    }
    *arr = temp;

    int i = *count - 1;
    while (i >= 0) {
        comparison_count++;
        if ((*arr)[i].id > s.id) {
            (*arr)[i + 1] = (*arr)[i];
            i--;
        }
        else {
            break;
        }
    }
    (*arr)[i + 1] = s;
    (*count)++;
}

int sorted_binary_search(Student* arr, int count, int id) {
    comparison_count = 0;
    int left = 0, right = count - 1;

    while (left <= right) {
        comparison_count++;
        int mid = left + (right - left) / 2;

        if (arr[mid].id == id) {
            return mid;
        }
        else if (arr[mid].id < id) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }
    return -1;
}

void sorted_delete(Student** arr, int* count, int id) {
    int idx = sorted_binary_search(*arr, *count, id);

    if (idx != -1) {
        for (int i = idx; i < *count - 1; i++) {
            (*arr)[i] = (*arr)[i + 1];
        }
        (*count)--;
        if (*count > 0) {
            Student* temp = (Student*)realloc(*arr, sizeof(Student) * (*count));
            if (temp) {
                *arr = temp;
            }
        }
    }
}

AVLNode* create_node(Student s) {
    AVLNode* node = (AVLNode*)malloc(sizeof(AVLNode));
    if (!node) {
        perror("노드 생성 실패");
        exit(1);
    }
    node->data = s;
    node->left = node->right = NULL;
    node->height = 1;
    return node;
}

AVLNode* rotate_right(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = get_max(get_height(y->left), get_height(y->right)) + 1;
    x->height = get_max(get_height(x->left), get_height(x->right)) + 1;

    return x;
}

AVLNode* rotate_left(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = get_max(get_height(x->left), get_height(x->right)) + 1;
    y->height = get_max(get_height(y->left), get_height(y->right)) + 1;

    return y;
}

AVLNode* avl_insert(AVLNode* node, Student s) {
    if (!node) return create_node(s);

    comparison_count++;
    if (s.id < node->data.id) {
        node->left = avl_insert(node->left, s);
    }
    else if (s.id > node->data.id) {
        node->right = avl_insert(node->right, s);
    }
    else
        return node; 


    node->height = 1 + get_max(get_height(node->left), get_height(node->right));
    int balance = get_balance(node);

    if (balance > 1 && s.id < node->left->data.id)
        return rotate_right(node);

    if (balance < -1 && s.id > node->right->data.id)
        return rotate_left(node);

    if (balance > 1 && s.id > node->left->data.id) {
        node->left = rotate_left(node->left);
        return rotate_right(node);
    }

    if (balance < -1 && s.id < node->right->data.id) {
        node->right = rotate_right(node->right);
        return rotate_left(node);
    }

    return node;
}

AVLNode* avl_search(AVLNode* node, int id) {
    comparison_count = 0;
    while (node) {
        comparison_count++;
        if (id == node->data.id) return node;
        else if (id < node->data.id) node = node->left;
        else node = node->right;
    }
    return NULL;
}

AVLNode* min_value_node(AVLNode* node) {
    AVLNode* current = node;
    while (current->left) current = current->left;
    return current;
}

AVLNode* avl_delete(AVLNode* root, int id) {
    if (!root) return root;

    comparison_count++;
    if (id < root->data.id) {
        root->left = avl_delete(root->left, id);
    }
    else if (id > root->data.id) {
        root->right = avl_delete(root->right, id);
    }
    else {
        if ((!root->left) || (!root->right)) {
            AVLNode* temp = root->left ? root->left : root->right;

            if (!temp) {
                temp = root;
                root = NULL;
            }
            else {
                *root = *temp;
            }
            free(temp);
        }
        else {
            AVLNode* temp = min_value_node(root->right);
            root->data = temp->data;
            root->right = avl_delete(root->right, temp->data.id);
        }
    }

    if (!root) return root;

    root->height = 1 + get_max(get_height(root->left), get_height(root->right));
    int balance = get_balance(root);

    if (balance > 1 && get_balance(root->left) >= 0)
        return rotate_right(root);

    if (balance > 1 && get_balance(root->left) < 0) {
        root->left = rotate_left(root->left);
        return rotate_right(root);
    }

    if (balance < -1 && get_balance(root->right) <= 0)
        return rotate_left(root);

    if (balance < -1 && get_balance(root->right) > 0) {
        root->right = rotate_right(root->right);
        return rotate_left(root);
    }

    return root;
}

void free_avl_tree(AVLNode* node) {
    if (node) {
        free_avl_tree(node->left);
        free_avl_tree(node->right);
        free(node);
    }
}

int compare_students(const void* a, const void* b) {
    Student* s1 = (Student*)a;
    Student* s2 = (Student*)b;
    return s1->id - s2->id;
}

int main(int argc, char* argv[]) {
    /* if (argc < 2) {
        fprintf(stderr, "사용법: %s <csv파일명>\n", argv[0]);
    } */

    const char* filename = (argc >= 2) ? argv[1] : "dataset_id_ascending.csv";

    int count;
    Student* original = load_students(filename, &count);

    if (!original) {
        fprintf(stderr, "데이터 로드 실패\n");
        return 1;
    }

    printf("=== 데이터 구조 성능 비교 분석 ===\n");
    printf("총 데이터 개수: %d\n\n", count);

    printf("[ 1. 비정렬 배열 ]\n");
    Student* unsorted = (Student*)malloc(sizeof(Student) * count);
    memcpy(unsorted, original, sizeof(Student) * count);
    int unsorted_count = count;

    Student new_student = original[count - 1];
    new_student.id = 99999;
    unsorted_insert(&unsorted, &unsorted_count, new_student);
    printf("삽입 (ID=%d): 비교 횟수 = 0 (맨 뒤 삽입)\n", new_student.id);

    int search_id = original[count / 2].id;
    unsorted_search(unsorted, unsorted_count, search_id);
    printf("검색 (ID=%d): 비교 횟수 = %lld\n", search_id, comparison_count);

    comparison_count = 0;
    unsorted_delete(&unsorted, &unsorted_count, search_id);
    printf("삭제 (ID=%d): 비교 횟수 = %lld\n\n", search_id, comparison_count);

    printf("[ 2. 정렬 배열 ]\n");
    Student* sorted = (Student*)malloc(sizeof(Student) * count);
    memcpy(sorted, original, sizeof(Student) * count);
    int sorted_count = count;

    qsort(sorted, sorted_count, sizeof(Student), compare_students);

    sorted_insert(&sorted, &sorted_count, new_student);
    printf("삽입 (ID=%d): 비교 횟수 = %lld\n", new_student.id, comparison_count);

    sorted_binary_search(sorted, sorted_count, search_id);
    printf("검색 (ID=%d): 비교 횟수 = %lld\n", search_id, comparison_count);

    comparison_count = 0;
    sorted_delete(&sorted, &sorted_count, search_id);
    printf("삭제 (ID=%d): 비교 횟수 = %lld (위치 탐색 비용)\n\n", search_id, comparison_count);

    printf("[ 3. AVL Tree ]\n");
    AVLNode* avl_root = NULL;

    comparison_count = 0;
    for (int i = 0; i < count; i++) {
        avl_root = avl_insert(avl_root, original[i]);
    }
    long long total_insert_comp = comparison_count;

    comparison_count = 0;
    avl_root = avl_insert(avl_root, new_student);
    printf("삽입 (ID=%d): 비교 횟수 = %lld\n", new_student.id, comparison_count);

    avl_search(avl_root, search_id);
    printf("검색 (ID=%d): 비교 횟수 = %lld\n", search_id, comparison_count);

    comparison_count = 0;
    avl_root = avl_delete(avl_root, search_id);
    printf("삭제 (ID=%d): 비교 횟수 = %lld\n\n", search_id, comparison_count);

   // printf("=== 분석 결과 요약 ===\n");
    //printf("AVL Tree 전체 구축 시 총 비교 횟수: %lld\n", total_insert_comp);
   // printf("평균 삽입당 비교 횟수: %.2f\n", (double)total_insert_comp / count);

    free(original);
    free(unsorted);
    free(sorted);
    free_avl_tree(avl_root);

    return 0;
}