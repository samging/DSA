/**
- Definition for a Node.
- struct Node {
-     int val;
-     int numNeighbors;
-     struct Node** neighbors;
- };
 */

struct Node* dfs(struct Node *s, struct Node** visited) {
    if (visited[s->val] != NULL) return visited[s->val];
    struct Node* emptyCopy = malloc(sizeof(struct Node));

    int size = s->numNeighbors;
    
    emptyCopy->val=s->val;
    emptyCopy->numNeighbors=s->numNeighbors;
    emptyCopy->neighbors=malloc(sizeof(struct Node*) * s->numNeighbors);
    visited[s->val]=emptyCopy;
    
    for (int i = 0; i < size; i++) {
        emptyCopy->neighbors[i] = dfs(s->neighbors[i], visited);
    }

    return emptyCopy;
}

struct Node* cloneGraph(struct Node *s) {
    if(s == NULL) return NULL;
    struct Node* visited[101] = { NULL };
    return dfs(s, visited);
}
