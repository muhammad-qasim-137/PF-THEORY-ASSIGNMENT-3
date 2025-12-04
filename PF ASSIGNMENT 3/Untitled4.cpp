#include <stdio.h>
struct book {
    int id;
    int popularity;
    int lastaccess;
};

int main() {
    int capacity, noOfqueries;
    scanf("%d %d", &capacity, &noOfqueries);

    struct book b[capacity];
    int count = 0;
    int lastaccess = 0; 

    for(int i = 0; i < capacity; i++) {
        b[i].id = -1;
    }

    for(int i = 0; i < noOfqueries; i++) {
        char op[10];
        int ID, popularity;
        scanf("%s", op);

        if(op[0] == 'A' && op[1] == 'D') { // ADD
            scanf("%d %d", &ID, &popularity);
            lastaccess++;
            int found = 0;
            for(int j = 0; j < count; j++) {
                if(b[j].id == ID) {
                    b[j].popularity = popularity;
                    b[j].lastaccess = lastaccess;
                    found = 1;
                    break;
                }
            }

            if(!found) {
                if(count < capacity) {
                    b[count].id = ID;
                    b[count].popularity = popularity;
                    b[count].lastaccess = lastaccess;
                    count++;
                } else {
                    int accessedindex = 0;
                    for(int j = 1; j < count; j++) {
                        if(b[j].lastaccess < b[accessedindex].lastaccess)
                            accessedindex = j;
                    }
                    b[accessedindex].id = ID;
                    b[accessedindex].popularity = popularity;
                    b[accessedindex].lastaccess = lastaccess;
                }
            }

        } else if(op[0] == 'A' && op[1] == 'C') { // ACCESS
            scanf("%d", &ID);
            lastaccess++;
            int found = 0;
            for(int j = 0; j < count; j++) {
                if(b[j].id == ID) {
                    printf("%d\n", b[j].popularity);
                    b[j].lastaccess = lastaccess;
                    found = 1;
                    break;
                }
            }
            if(!found) {
                printf("-1\n");
            }
        }
    }

    return 0;
}
