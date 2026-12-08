#include "./graph.h"

// Main graph structure,
graph Gph1[NODES_LEN];
// Node elements, array
char nodes[NODES_LEN];

////////////////        graph node functions         ////////////////////

void graph_init(int size) {
    int i, j;

    for(i=0; i<size; i++) { 
        nodes[i]    = 0;
        Gph1[i].src = 0;
        for(j=0; j<size; j++) {
            Gph1[i].weight[j]     = 0;
            Gph1[i].destNodes[j]  = false;
            Gph1[i].visitedNode[j]  = false;
        }
    }
}

bool graph_add_node(char nodeName) {
    int i;

    // nodeName should be b/w range of NODE_NAME_MIN to NODE_NAME_MAX
    if (nodeName < NODE_NAME_MIN || nodeName > NODE_NAME_MAX) {
        printf("Node name is out of range defined '%c' to '%c' \n", NODE_NAME_MIN, NODE_NAME_MAX);
        return false;
    }

    // Check for nodeName is already present
    for(i=0; i < NODES_LEN; i++) {
        if (nodes[i] == nodeName) {
            printf("Node %c is already present at index: %d\n", nodeName, i);
            return false;
        }
    }

    // Insert nodeName into array.
    for(i=0; i < NODES_LEN; i++) {
        if (nodes[i] == 0) {
            nodes[i] = nodeName;
            return true;
        }
    }

    printf("Array is Full, Couldn't able to add Node: %c\n", nodeName);
    return false;
}

int graph_get_node_index(char nodeName) {
    int i;

    // check for input nodeName should be in within provided range.
    if(nodeName < NODE_NAME_MIN || nodeName > NODE_NAME_MAX) {
        printf("Get Node Index is out of range: %c <-> %c, but provided %2X\n", NODE_NAME_MIN, NODE_NAME_MAX, nodeName);
        return -1;
    }

    // Check for nodeName with the existing list
    for(i=0; i < NODES_LEN; i++) {
        if(nodes[i] == nodeName)
            return i;
    }
    return -1;
}

char graph_get_node_name(int index) {
    // Check if node is created or not.
    if(nodes[index] != 0)
        return nodes[index];

    return -1;
}

////////////////        graph vertex function         ////////////////////

bool graph_add_edge(char src, char dest, bool direction, int weight) {
    // Checks for graph node is present or not
    if (-1 == graph_get_node_index(src) || -1 == graph_get_node_index(dest)) {
        printf("Src %c or Dest %c are not defined\n", src, dest);
        return false;
    }

    // Check for src and dest are not same
    if (src == dest) {
        printf("Src %c and Dest %c are can't be same\n", src, dest);
        return false;
    }

    // weight should be greater than 0
    if( weight < EDGE_WEIGHT_MIN || weight > EDGE_WEIGHT_MAX ) {
        printf("Src %c and Dest %c, weight should be in range %d <-> %d\n", src, dest, EDGE_WEIGHT_MIN, EDGE_WEIGHT_MAX);
        return false;
    }

    // Create connection b/w src and dest
    Gph1[graph_get_node_index(src)].destNodes[graph_get_node_index(dest)] = true;
    // Adding weight
    Gph1[graph_get_node_index(src)].weight[graph_get_node_index(dest)]     = weight;

    // if it is Bi-Direction connection, connect the otherway around also.
    if (direction) {
        Gph1[graph_get_node_index(dest)].destNodes[graph_get_node_index(src)] = true;
        // Adding weight
        Gph1[graph_get_node_index(dest)].weight[graph_get_node_index(src)]    = weight;
    }

    return true;
}

bool graph_remove_edge(char src, char dest) {
    // Check for graph node is present or not
    if (-1 == graph_get_node_index(src) || -1 == graph_get_node_index(dest)) {
        printf("Src %c or Dest %c are not defined\n", src, dest);
        return false;
    }

    // Check for is there any connection b/w src -> dest
    if (!graph_check_edge(src, dest)) {
        printf("There is no connection b/w %c -> %c\n", src, dest);
        return false;
    }

    // Remove the connection
    Gph1[graph_get_node_index(src)].destNodes[graph_get_node_index(dest)] = false;
    // Clearing weight
    Gph1[graph_get_node_index(src)].weight[graph_get_node_index(dest)]    = 0;
    return true;
}

bool graph_check_edge(char src, char dest) {
    // Check for graph node is present or not
    if (-1 == graph_get_node_index(src) || -1 == graph_get_node_index(dest)) {
        printf("Src %c or Dest %c are not defined\n", src, dest);
        return false;
    }

    // Connection is present, then it set to 1.
    return (Gph1[graph_get_node_index(src)].destNodes[graph_get_node_index(dest)] == 1);
}

// Get the weight of the edge
int graph_get_weight_edge(int srcIdx, int destIdx) {
    // check for src and dest index are valid
    if (-1 == graph_get_node_name(srcIdx) || -1 == graph_get_node_name(destIdx)) {
        printf("SrcIdx %d or DestIdx %d are not a valid index\n", srcIdx, destIdx);
        return -1;
    }

    // check the edge is valid or not
    if (false == graph_check_edge( graph_get_node_name(srcIdx), graph_get_node_name(destIdx))) {
        printf("Src %c and Dest %c, there is no connected edge between\n", graph_get_node_name(srcIdx), graph_get_node_name(destIdx));
        return -1;
    }

    return Gph1[srcIdx].weight[destIdx];
}

bool graph_check_node_visited(int src, int dest) {
    return Gph1[src].visitedNode[dest]==1;
}

bool graph_set_node_visited(int src, int dest) {
    if (false == graph_check_edge(graph_get_node_name(src), graph_get_node_name(dest))) {
        printf("Provided nodes [%c] -> [%c], there is no edge in between\n", graph_get_node_name(src), graph_get_node_name(dest));
        return false;
    }

    // Undirected edges are stored both ways; mark both so the same edge
    // is not picked again as dest -> src with the same weight.
    Gph1[src].visitedNode[dest] = 1;
    if (true == graph_check_edge(graph_get_node_name(dest), graph_get_node_name(src))) {
        Gph1[dest].visitedNode[src] = 1;
    }
    return true;
}

void graph_get_least_weight(int *srcPtr, int *destPtr) {
    int i, j;
    // configure morethan max range
    int lwrWt = EDGE_WEIGHT_MAX+1;
    
    for(i=0; i<NODES_LEN; i++) {
        for(j=0; j<NODES_LEN; j++) {
            // checks for edge b/w i -> j and also, already vertex is visited or not
            if ((true == graph_check_edge(graph_get_node_name(i), graph_get_node_name(j)) 
                && false == graph_check_node_visited(i, j))) {
		        // check for weight of edge is lower than, lwrWt
		        if (lwrWt > graph_get_weight_edge(i, j)) {
		            // update the node indexes.
		            *srcPtr  = i;
		            *destPtr = j;
		            // update with latest lower weight
		            lwrWt    = graph_get_weight_edge(i, j);
		        }
	        }
	    }
    }
}

void graph_iterate(bool *visitedNodePtr, int srcNodeIdx) {
    int i;

    // Check for nodeIdx is legit or not.
    if(-1 == graph_get_node_name(srcNodeIdx)) {
        printf("Invalid node index: %d, returning from here\n", srcNodeIdx);
        return;
    }

    sleep(1);
    // Iterate over the nodes which are connected to nodeIdx
    printf("Iterate: src node [%c]\n", graph_get_node_name(srcNodeIdx));
    for(i=0; i < NODES_LEN; i++) {
        // check for vertex is already visited or not.
        // Only considering
        if (graph_check_node_visited(srcNodeIdx, i)
        && graph_check_edge(graph_get_node_name(srcNodeIdx), graph_get_node_name(i)) ) {
        // && false == graph_check_node_visited(i, srcNodeIdx)) {

            // This means node is already visited, marked as visited.
            printf("Iterate: [%c] -> [%c] node visited\n", graph_get_node_name(srcNodeIdx), graph_get_node_name(i));
            *(visitedNodePtr+srcNodeIdx) = true;
            *(visitedNodePtr+i) = true;
            // follow-up for the next node.
            graph_iterate(visitedNodePtr, i);
        }
    }
}

bool graph_traverse(int src) {
    bool visitedNode[NODES_LEN] = {false};

    graph_iterate(visitedNode, src);
    // This is the wrong place to call this function.... 
    // But aiyana sare call chestunna, malli ee func create cheyadam kanna, idhi bttr. 
    return allNodesVisited(visitedNode, NODES_LEN);
}

void graph_print() {
    int i, j;

    printf("\t ");
    for(i=0; i < NODES_LEN; i++) {
        // Check for non-empty node element in array
        if (nodes[i] != 0) {
            printf(" %c", nodes[i]);
        }
    }
    printf("\n");

    // Print connection data
    for (i=0; i < NODES_LEN; i++) {
        // Check for non-empty node element in array
        if (nodes[i] != 0) {
            printf("\t%c ", nodes[i]);
        }

        // Check for non-empty node element in array
        for(j=0; j < NODES_LEN; j++) {
            if (nodes[j] != 0 && nodes[i] != 0) {
                printf("%d ", Gph1[i].destNodes[j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

