#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100

typedef struct Node {
    int userID;
    struct Node* next;
} Node;

Node* adjList[MAX_USERS];  // Adjacency list to store friendships
int userCount = 0;

// Add a user if not already added
void addUser(int userID) {
    if (adjList[userID] == NULL) {
        adjList[userID] = NULL;  // Initialize empty list
        if (userID >= userCount) {
            userCount = userID + 1;
        }
    }
}

// Add friendship (bidirectional)
void addFriendship(int u, int v) {
    Node* newNode1 = (Node*)malloc(sizeof(Node));
    newNode1->userID = v;
    newNode1->next = adjList[u];
    adjList[u] = newNode1;

    Node* newNode2 = (Node*)malloc(sizeof(Node));
    newNode2->userID = u;
    newNode2->next = adjList[v];
    adjList[v] = newNode2;
}

// Check if two users are already friends
int areFriends(int u, int v) {
    Node* temp = adjList[u];
    while (temp != NULL) {
        if (temp->userID == v) return 1;
        temp = temp->next;
    }
    return 0;
}

// Suggest friends of friends (BFS to level 2)
void suggestFriends(int userID) {
    int visited[MAX_USERS] = {0};
    int level[MAX_USERS] = {0};

    int queue[MAX_USERS];
    int front = 0, rear = 0;

    visited[userID] = 1;
    level[userID] = 0;
    queue[rear++] = userID;

    printf("\nFriend Suggestions for User %d:\n", userID);

    while (front < rear) {
        int current = queue[front++];
        Node* temp = adjList[current];

        while (temp != NULL) {
            int neighbor = temp->userID;
            if (!visited[neighbor]) {
                visited[neighbor] = 1;
                level[neighbor] = level[current] + 1;
                queue[rear++] = neighbor;

                // Suggest only friends of friends
                if (level[neighbor] == 2 && !areFriends(userID, neighbor)) {
                    printf(" - User %d\n", neighbor);
                }
            }
            temp = temp->next;
        }
    }
}

// Display mutual friends between two users
void mutualFriends(int u, int v) {
    printf("\nMutual Friends between User %d and User %d:\n", u, v);
    Node* temp1 = adjList[u];
    while (temp1 != NULL) {
        Node* temp2 = adjList[v];
        while (temp2 != NULL) {
            if (temp1->userID == temp2->userID) {
                printf(" - User %d\n", temp1->userID);
            }
            temp2 = temp2->next;
        }
        temp1 = temp1->next;
    }
}

// Display friend list of a user
void showFriends(int userID) {
    printf("Friends of User %d: ", userID);
    Node* temp = adjList[userID];
    while (temp != NULL) {
        printf("%d ", temp->userID);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    int choice, u, v;

    while (1) {
        printf("\n---- Social Network ----\n");
        printf("1. Add User\n");
        printf("2. Add Friendship\n");
        printf("3. Show Friend List\n");
        printf("4. Suggest Friends\n");
        printf("5. Show Mutual Friends\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter User ID: ");
                scanf("%d", &u);
                addUser(u);
                printf("User %d added.\n", u);
                break;

            case 2:
                printf("Enter two User IDs (u v): ");
                scanf("%d %d", &u, &v);
                addUser(u);
                addUser(v);
                addFriendship(u, v);
                printf("Friendship added between %d and %d.\n", u, v);
                break;

            case 3:
                printf("Enter User ID: ");
                scanf("%d", &u);
                showFriends(u);
                break;

            case 4:
                printf("Enter User ID: ");
                scanf("%d", &u);
                suggestFriends(u);
                break;

            case 5:
                printf("Enter two User IDs (u v): ");
                scanf("%d %d", &u, &v);
                mutualFriends(u, v);
                break;

            case 6:
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}

