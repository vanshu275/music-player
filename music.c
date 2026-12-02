
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Song Node Structure (Doubly Circular Linked List)
typedef struct Song {
    char title[100];
    char artist[100];
    struct Song* next;
    struct Song* prev;
} Song;

Song* head = NULL;
Song* current = NULL;
int repeatMode = 0; // 0 = Off, 1 = Repeat One, 2 = Repeat All

// Function to create a new song node
Song* createSong(char* title, char* artist) {
    Song* newSong = (Song*)malloc(sizeof(Song));
    strcpy(newSong->title, title);
    strcpy(newSong->artist, artist);
    newSong->next = newSong->prev = NULL;
    return newSong;
}

// 1. Add Song to Playlist
void addSong() {
    char title[100], artist[100];

    printf("Enter Song Title: ");
    scanf(" %[^\n]", title);

    printf("Enter Artist Name: ");
    scanf(" %[^\n]", artist);

    Song* newSong = createSong(title, artist);

    if (head == NULL) {
        head = newSong;
        head->next = head;
        head->prev = head;
        current = head;
    } else {
        Song* tail = head->prev;
        tail->next = newSong;
        newSong->prev = tail;
        newSong->next = head;
        head->prev = newSong;
    }

    printf("\n[+] '%s' by %s has been added to the playlist!\n", title, artist);
}

// 2. Delete Song from Playlist
void deleteSong() {
    if (head == NULL) {
        printf("\n[!] Playlist is empty. Nothing to delete.\n");
        return;
    }

    char title[100];

    printf("Enter the song title to delete: ");
    scanf(" %[^\n]", title);

    Song* temp = head;
    int found = 0;

    do {
        if (strcasecmp(temp->title, title) == 0) {
            found = 1;
            break;
        }
        temp = temp->next;
    } while (temp != head);

    if (!found) {
        printf("\n[!] Song '%s' was not found.\n", title);
        return;
    }

    // If there is only one song in the playlist
    if (temp->next == temp) {
        head = NULL;
        current = NULL;
    } else {
        temp->prev->next = temp->next;
        temp->next->prev = temp->prev;

        if (temp == head)
            head = temp->next;

        if (temp == current)
            current = temp->next;
    }

    free(temp);
    printf("\n[-] '%s' has been deleted from the playlist!\n", title);
}

// 3. Play Next Song
void nextSong() {
    if (current == NULL) {
        printf("\n[!] Playlist is empty!\n");
        return;
    }

    if (repeatMode == 1) {
        printf("\n[Repeat One] Playing again: '%s' - %s\n",
               current->title, current->artist);
        return;
    }

    if (repeatMode == 0 && current->next == head) {
        printf("\n[!] End of playlist reached. Enable Repeat All to continue looping.\n");
        return;
    }

    current = current->next;

    printf("\n[>>] Now Playing: '%s' by %s\n",
           current->title, current->artist);
}

// 4. Play Previous Song
void prevSong() {
    if (current == NULL) {
        printf("\n[!] Playlist is empty!\n");
        return;
    }

    if (repeatMode == 1) {
        printf("\n[Repeat One] Playing again: '%s' - %s\n",
               current->title, current->artist);
        return;
    }

    if (repeatMode == 0 && current == head) {
        printf("\n[!] You are already at the first song.\n");
        return;
    }

    current = current->prev;

    printf("\n[<<] Now Playing: '%s' by %s\n",
           current->title, current->artist);
}

// 5. Shuffle Playlist
void shufflePlaylist() {
    if (head == NULL || head->next == head) {
        printf("\n[!] At least 2 songs are required to shuffle the playlist.\n");
        return;
    }

    // Count total songs
    int count = 0;
    Song* temp = head;

    do {
        count++;
        temp = temp->next;
    } while (temp != head);

    // Store nodes in an array
    Song** arr = (Song**)malloc(count * sizeof(Song*));

    temp = head;

    for (int i = 0; i < count; i++) {
        arr[i] = temp;
        temp = temp->next;
    }

    // Fisher-Yates Shuffle Algorithm
    srand(time(NULL));

    for (int i = count - 1; i > 0; i--) {
        int j = rand() % (i + 1);

        Song* swapTemp = arr[i];
        arr[i] = arr[j];
        arr[j] = swapTemp;
    }

    // Reconnect nodes into a circular doubly linked list
    for (int i = 0; i < count; i++) {
        arr[i]->next = arr[(i + 1) % count];
        arr[i]->prev = arr[(i - 1 + count) % count];
    }

    head = arr[0];
    current = head;

    free(arr);

    printf("\n[~] Playlist shuffled! Now Playing: '%s' by %s\n",
           current->title, current->artist);
}

// 6. Toggle Repeat Mode
void toggleRepeat() {
    repeatMode = (repeatMode + 1) % 3;

    if (repeatMode == 0)
        printf("\n[R] Repeat Mode: OFF\n");
    else if (repeatMode == 1)
        printf("\n[R] Repeat Mode: REPEAT ONE (Current song will repeat)\n");
    else
        printf("\n[R] Repeat Mode: REPEAT ALL (Entire playlist will repeat)\n");
}

// 7. Display Playlist
void displayPlaylist() {
    if (head == NULL) {
        printf("\n[!] Playlist is empty!\n");
        return;
    }

    printf("\n================ YOUR PLAYLIST ================\n");

    Song* temp = head;
    int index = 1;

    do {
        if (temp == current)
            printf(" -> %d. %s - %s  [NOW PLAYING]\n",
                   index, temp->title, temp->artist);
        else
            printf("    %d. %s - %s\n",
                   index, temp->title, temp->artist);

        temp = temp->next;
        index++;

    } while (temp != head);

    printf("===============================================\n");
}

// Main Menu
int main() {
    int choice;

    while (1) {
        printf("\n--- MUSIC PLAYLIST MANAGER ---\n");

        if (current != NULL) {
            printf("Playing: %s (%s) | Repeat: %s\n",
                   current->title, current->artist,
                   repeatMode == 0 ? "OFF" :
                   (repeatMode == 1 ? "ONE" : "ALL"));
        }

        printf("1. Add Song\n");
        printf("2. Delete Song\n");
        printf("3. Next Song\n");
        printf("4. Previous Song\n");
        printf("5. Shuffle Playlist\n");
        printf("6. Toggle Repeat Mode\n");
        printf("7. Display Playlist\n");
        printf("8. Exit\n");

        printf("Enter your choice (1-8): ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("\n[!] Please enter a valid number.\n");
            continue;
        }

        switch (choice) {
            case 1: addSong(); break;
            case 2: deleteSong(); break;
            case 3: nextSong(); break;
            case 4: prevSong(); break;
            case 5: shufflePlaylist(); break;
            case 6: toggleRepeat(); break;
            case 7: displayPlaylist(); break;

            case 8:
                printf("\nMusic Player is shutting down. Goodbye!\n");
                exit(0);

            default:
                printf("\n[!] Invalid choice! Please select a number between 1 and 8.\n");
        }
    }

    return 0;
}