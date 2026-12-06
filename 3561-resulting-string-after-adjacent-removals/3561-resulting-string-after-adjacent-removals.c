bool check (char a, char b) {
    int diff = a - b;
    if (diff < 0) {
        diff = -diff;
    }
    return diff == 1 | diff == 25;
}

char* resultingString(char* s) {
    int n = strlen(s);
    char* stack = malloc(sizeof(char) * (n + 1));

    int top = 0;
    for (int i = 0; i < n; i++) {
        if (top > 0 && check(stack[top - 1], s[i])) {
            top--;
        }
        else {
            stack[top++] = s[i];
        }
    }

    stack[top] = '\0';
    return stack;
}