
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

typedef struct Node {
	int data;
	int idx;
	struct Node* next;
	struct Node* prev;
}Node;

Node* head;

void initList() {
	Node* dummy = malloc(sizeof(Node));
	dummy->next = dummy;
	dummy->prev = dummy;
	dummy->data = -INT_MAX;
	dummy->idx = INT_MAX;
	head = dummy;
}

void push_back(int data, int idx) {
	Node* newNode = malloc(sizeof(Node));
	newNode->data = data;
	newNode->idx = idx;

	Node* tail = head->prev;
	newNode->next = head;
	newNode->prev = tail;
	head->prev = newNode;
	tail->next = newNode;
}
void pop_front() {
	Node* target = head->next;

	head->next = target->next;
	target->next->prev = head;
	free(target);
}

void pop_back() {
	Node* target = head->prev;

	if (target == head) return;
	target->prev->next = head;
	head->prev = target->prev;
	free(target);
}

int main(void) {
	initList();
	int n, l;
	scanf("%d %d", &n, &l);
	
	for (int i = 0; i < n; i++) {
		int data;
		scanf("%d", &data);
		while (head->prev->data >= data) pop_back();
		if (i - head->next->idx > l - 1) pop_front();
		push_back(data, i);
		printf("%d ", head->next->data);
	}
	return 0;
}