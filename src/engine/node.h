#ifndef NODE
#define NODE

#include "node.h"
#include "renderer.h"

typedef struct node {
    int node_id;
    char* name;
    struct node* children_nodes;
    int children_nodes_count;
    mesh* mesh;
    vec3 global_position;
    versor global_rotation;
    vec3 position;
    versor rotation;
} node;

#endif