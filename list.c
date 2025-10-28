#include "list.h"
#include <string.h>

list_t* list_alloc() {
    list_t* list = (list_t*)malloc(sizeof(list_t));
    list->head = NULL;
    return list;
}

void list_free(list_t* list) {
    node_t* current = list->head;
    node_t* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    free(list);
}

void list_add_to_front(list_t* list, int value) {
    node_t* new_node = (node_t*)malloc(sizeof(node_t));
    new_node->value = value;
    new_node->next = list->head;
    list->head = new_node;
}

void list_add_to_back(list_t* list, int value) {
    node_t* new_node = (node_t*)malloc(sizeof(node_t));
    new_node->value = value;
    new_node->next = NULL;

    if (list->head == NULL) {
        list->head = new_node;
        return;
    }

    node_t* current = list->head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_node;
}

void list_add_at_index(list_t* list, int index, int value) {
    if (index == 0) {
        list_add_to_front(list, value);
        return;
    }

    node_t* current = list->head;
    for (int i = 0; current != NULL && i < index - 1; i++) {
        current = current->next;
    }

    if (current == NULL) return;

    node_t* new_node = (node_t*)malloc(sizeof(node_t));
    new_node->value = value;
    new_node->next = current->next;
    current->next = new_node;
}

int list_remove_from_front(list_t* list) {
    if (list->head == NULL) return -1;

    node_t* temp = list->head;
    int value = temp->value;
    list->head = list->head->next;
    free(temp);
    return value;
}

int list_remove_from_back(list_t* list) {
    if (list->head == NULL) return -1;
    if (list->head->next == NULL) {
        int value = list->head->value;
        free(list->head);
        list->head = NULL;
        return value;
    }

    node_t* current = list->head;
    while (current->next->next != NULL) {
        current = current->next;
    }

    int value = current->next->value;
    free(current->next);
    current->next = NULL;
    return value;
}

int list_remove_at_index(list_t* list, int index) {
    if (index == 0) return list_remove_from_front(list);

    node_t* current = list->head;
    for (int i = 0; current != NULL && i < index - 1; i++) {
        current = current->next;
    }

    if (current == NULL || current->next == NULL) return -1;

    node_t* temp = current->next;
    int value = temp->value;
    current->next = temp->next;
    free(temp);
    return value;
}

int list_is_in(list_t* list, int value) {
    node_t* current = list->head;
    while (current != NULL) {
        if (current->value == value) return 1;
        current = current->next;
    }
    return 0;
}

int list_get_elem_at(list_t* list, int index) {
    node_t* current = list->head;
    for (int i = 0; current != NULL && i < index; i++) {
        current = current->next;
    }
    if (current == NULL) return -1;
    return current->value;
}

int list_length(list_t* list) {
    int count = 0;
    node_t* current = list->head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

char* listToString(list_t* list) {
    static char buffer[256];
    buffer[0] = '\0';
    node_t* current = list->head;

    while (current != NULL) {
        char temp[16];
        sprintf(temp, "%d ", current->value);
        strcat(buffer, temp);
        current = current->next;
    }

    if (strlen(buffer) == 0) strcpy(buffer, "(empty)");
    return buffer;
}

