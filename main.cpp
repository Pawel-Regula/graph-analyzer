#include <iostream>
#include <algorithm>

using namespace std;

#define GREEDY_COLORING 1
#define LF_COLORING 2

typedef unsigned int uint;
typedef unsigned long long ullong;

class Queue
{
public:

    Queue(const uint num_vertices)
    {
        this->stored_vertex_count = 0;
        this->queue_size = num_vertices;
        this->array = new uint[this->queue_size + 1];
        this->head = 0;
        this->tail = 0;
    }

    ~Queue()
    {
        delete[] array;
    }

    const void enqueue(const uint number)
    {
        this->array[this->tail] = number;

        this->stored_vertex_count++;

        this->tail = (this->tail + 1) % this->queue_size;
    }

    const uint getStoredVertexCount() const
    {
        return this->stored_vertex_count;
    }

    const bool isEmpty() const
    {
        if (head == tail) return true;

        return false;
    }

    const void dequeue()
    {
        this->head = (this->head + 1) % this->queue_size;
    }

    const uint peek() const
    {
        return array[this->head];
    }

private:

    uint queue_size;
    uint* array;
    uint stored_vertex_count;

    // indices of given array elements
    uint head, tail;
};

class Vertex {

public:

    Vertex()
    {
        this->connected_component_number = 0;
        this->neighbors = nullptr;
        this->neighbor_count = 0;
        this->selected_half = 0;
        this->curr_distance = 0;
        this->max_distance = 0;
        this->was_color_set_greedy = false;
        this->was_color_set_LF = false;
        this->min_occupied_color_greedy = 0;
        this->min_occupied_color_LF = 0;
    }

    ~Vertex()
    {
        delete[] neighbors;
    }

    /*
    * Neighborhood methods
    */
    const void setStructure(uint neighbor_count)
    {
        this->neighbor_count = neighbor_count;

        if (neighbors) delete[] neighbors;

        neighbors = new uint[neighbor_count];
    }

    const void addNextNeighbor(const uint neighbor, const uint index)
    {
        neighbors[index] = neighbor;
    }

    const uint& operator[](const uint i) const
    {
        return neighbors[i];
    }

    const uint getNeighborCount() const
    {
        return neighbor_count;
    }

    /*
    * Connected component methods (Task 2)
    */

    const uint getConnectedComponentNumber() const
    {
        return connected_component_number;
    }

    void setConnectedComponentNumber(const uint connected_component_number)
    {
        this->connected_component_number = connected_component_number;
    }

    /*
    * Bipartiteness methods (Task 3)
    */
    const char getHalf() const
    {
        return selected_half;
    }

    void setHalf(const unsigned char half)
    {
        this->selected_half = half;
    }
    /*
    * Eccentricity methods (Task 5)
    */
    const uint getDistance() const
    {
        return curr_distance;
    }

    const void setDistance(const uint curr_distance)
    {
        this->curr_distance = curr_distance;
    }

    const uint getMaxDistance() const
    {
        return max_distance;
    }

    void setMaxDistance(const uint max_distance)
    {
        this->max_distance = max_distance;
    }

    /*
    * Methods for greedy coloring (Task 5a)
    */

    const uint getMinOccupiedColorGreedy() const
    {
        return min_occupied_color_greedy;
    }

    const bool wasColorSetGreedy() const
    {
        return this->was_color_set_greedy;
    }

    const void setWasColorSetGreedy(const bool was_color_set)
    {
        this->was_color_set_greedy = was_color_set;
    }

    const void setMinOccupiedColorGreedy(const uint min_occupied_color)
    {
        this->min_occupied_color_greedy = min_occupied_color;
    }

    /*
    * Methods for LF coloring (Task 6b)
    */

    const void setWasColorSetLF(const bool was_color_set2)
    {
        this->was_color_set_LF = was_color_set2;
    }

    const uint getMinOccupiedColorLF() const
    {
        return min_occupied_color_LF;
    }

    const bool wasColorSetLF() const
    {
        return this->was_color_set_LF;
    }


    const void setMinOccupiedColorLF(const uint min_occupied_color2)
    {
        this->min_occupied_color_LF = min_occupied_color2;
    }


private:
    // Neighborhood
    uint *neighbors;
    uint neighbor_count;

    // Connected component
    uint connected_component_number;

    // Bipartiteness
    char selected_half;

    // Eccentricity
    uint curr_distance;
    uint max_distance;

    // Greedy Coloring
    ullong min_occupied_color_greedy;
    bool was_color_set_greedy;

    // LF Coloring
    bool was_color_set_LF;
    uint min_occupied_color_LF;
};

struct AdditionalAnswers {
    pair<uint, uint>* degree_sequence = nullptr;
    uint component_count = 0;
    bool is_bipartite = true;
    ullong edge_sum = 0;
};

void freeMemory(Vertex* graph, AdditionalAnswers& additional_answers) {

    delete[] graph;
    delete[] additional_answers.degree_sequence;
}

void loadGraph(Vertex graph[], AdditionalAnswers& additional_answers, const uint num_vertices) {

    uint num_neighbors, vertex;

    for (uint i = 0; i < num_vertices; i++)
    {
        cin >> num_neighbors;

        graph[i].setStructure(num_neighbors);
        // we use this info for sorting
        additional_answers.degree_sequence[i].second = i;
        additional_answers.degree_sequence[i].first = num_neighbors;
        // we use this info for task 8
        additional_answers.edge_sum += num_neighbors;

        for (uint j = 0; j < num_neighbors; j++)
        {
            cin >> vertex;
            // IN THE PROJECT WE INDEX THE GRAPH FROM 1 (I DO IT FROM 0)
            graph[i].addNextNeighbor(vertex - 1, j);
        }
    }
}

void printAnswers(Vertex* graph, AdditionalAnswers& additional_answers, const ullong num_vertices) {

    // 1. degree sequence
    for (uint i = 0; i < num_vertices; i++) cout << additional_answers.degree_sequence[i].first << " "; cout << '\n';
    // 2. number of connected components
    cout << additional_answers.component_count << '\n';
    // 3. bipartiteness of graph
    cout << (additional_answers.is_bipartite ? 'T' : 'F') << '\n';
    // 4. eccentricities of vertices
    for (uint i = 0; i < num_vertices; i++) cout << graph[i].getMaxDistance() << " "; cout << '\n';
    // 6a. colors by greedy method
    for (ullong i = 0; i < num_vertices; i++) cout << graph[i].getMinOccupiedColorGreedy() + 1 << " "; cout << '\n';
    // 6b. colors by LF method
    for (ullong i = 0; i < num_vertices; i++) cout << graph[i].getMinOccupiedColorLF() + 1 << " "; cout << '\n';
    // 8. number of edges in the complement graph
    cout << num_vertices * (num_vertices - 1) / 2 - (additional_answers.edge_sum / 2) << '\n';
}

/*
* Function determines answers for tasks 2, 3, 4
*/
void BFS(Vertex graph[], bool& is_bipartite, uint root, uint connected_component_number,
    uint num_vertices) {

    Queue queue(num_vertices);

    queue.enqueue(root);
    graph[root].setConnectedComponentNumber(connected_component_number);
    if (graph[root].getHalf() == 0) graph[root].setHalf('L'); // L = Left

    graph[root].setDistance(0);

    while (!queue.isEmpty())
    {
        unsigned int vertex = queue.peek();
        queue.dequeue();

        char set_half = (graph[vertex].getHalf() == 'L' ? 'R' : 'L'); // R = Right

        for (uint i = 0; i < graph[vertex].getNeighborCount(); i++)
        {
            unsigned int neighbor = graph[vertex][i];
            if (graph[neighbor].getConnectedComponentNumber() != connected_component_number)
            {
                queue.enqueue(neighbor);
                graph[neighbor].setConnectedComponentNumber(connected_component_number);

                graph[neighbor].setHalf(set_half);

                graph[neighbor].setDistance(graph[vertex].getDistance() + 1);
                graph[root].setMaxDistance(graph[neighbor].getDistance());

                if (queue.getStoredVertexCount() == num_vertices) return;

            }
            else if (is_bipartite && graph[neighbor].getHalf() == graph[vertex].getHalf())
            {
                is_bipartite = false;
            }
        }
    }
}

void determineVertexFeatures(Vertex* graph, AdditionalAnswers& additional_answers, const int num_vertices) {

    for (int i = 0; i < num_vertices; i++)
    {
        if (graph[i].getConnectedComponentNumber() == 0) additional_answers.component_count++;

        // we send (i + 1) to the function because array is zeroed, and initial i = 0
        BFS(graph, additional_answers.is_bipartite, i, i + 1, num_vertices);
    }
}

void freeMergeMemory(pair<uint, uint>* valuesOnLeft, pair<uint, uint>* valuesOnRight) {

    delete[] valuesOnLeft;
    delete[] valuesOnRight;
}

void merge(pair<uint , uint> arr[], uint left, uint mid, uint right) {
    uint leftSize = mid - left + 1;
    uint rightSize = right - mid;

    pair<uint, uint>* valuesOnLeft = new pair<uint, uint>[leftSize];
    pair<uint, uint>* valuesOnRight = new pair<uint, uint>[rightSize];

    for (uint i = 0; i < leftSize; i++) valuesOnLeft[i] = arr[left + i];
    for (uint i = 0; i < rightSize; i++) valuesOnRight[i] = arr[mid + i + 1];

    uint i = 0, j = 0, k = left;
    while (i < leftSize && j < rightSize)
    {
        if (valuesOnLeft[i].first >= valuesOnRight[j].first) {
            arr[k] = valuesOnLeft[i];
            i++;
        }
        else {
            arr[k] = valuesOnRight[j];
            j++;
        }
        k++;
    }

    while (i < leftSize)
    {
        arr[k] = valuesOnLeft[i];
        i++;
        k++;
    }

    while (j < rightSize)
    {
        arr[k] = valuesOnRight[j];
        j++;
        k++;
    }

    freeMergeMemory(valuesOnLeft, valuesOnRight);
}

void mergeSort(pair<uint , uint> degree_sequence[], uint left, uint right) {

    uint mid;

    if (left < right)
    {
        mid = left + (right - left) / 2;

        mergeSort(degree_sequence, left, mid);
        mergeSort(degree_sequence, mid + 1, right);

        merge(degree_sequence, left, mid, right);
    }
}

void markColorsGreedy(Vertex* graph, uint* occupied_colors, const ullong check_vertex,
    const ullong truth_val)
{

    for (ullong i = 0; i < graph[check_vertex].getNeighborCount(); i++)
    {
        if (graph[graph[check_vertex][i]].wasColorSetGreedy())
            occupied_colors[graph[graph[check_vertex][i]].getMinOccupiedColorGreedy()] = truth_val;
    }

}

void markColorsLF(Vertex* graph, uint* occupied_colors, const ullong check_vertex,
    const ullong truth_val)
{

    for (ullong i = 0; i < graph[check_vertex].getNeighborCount(); i++)
    {
        if (graph[graph[check_vertex][i]].wasColorSetLF())
            occupied_colors[graph[graph[check_vertex][i]].getMinOccupiedColorLF()] = truth_val;
    }

}

void determineColorForVertex(Vertex* graph, uint* occupied_colors, const ullong check_vertex,
    const ullong truth_val, const uint coloring_method)
{
    if (coloring_method == GREEDY_COLORING) markColorsGreedy(graph, occupied_colors, check_vertex, truth_val);
    else if (coloring_method == LF_COLORING) markColorsLF(graph, occupied_colors, check_vertex, truth_val);

    ullong j = 0;

    while (occupied_colors[j] == truth_val) j++;

    if (coloring_method == GREEDY_COLORING)
    {
        graph[check_vertex].setMinOccupiedColorGreedy(j);
        graph[check_vertex].setWasColorSetGreedy(true);
    }
    else if (coloring_method == LF_COLORING)
    {
        graph[check_vertex].setMinOccupiedColorLF(j);
        graph[check_vertex].setWasColorSetLF(true);
    }
}

// Task 5a, 5b
void allColors(Vertex* graph, AdditionalAnswers& additional_answers, const ullong num_vertices)
{
    uint* occupied_colors = new uint[num_vertices + 2];
    for (ullong i = 0; i < num_vertices + 2; i++) occupied_colors[i] = 0;

    for (ullong i = 0; i < num_vertices; i++)
    {
        determineColorForVertex(graph, occupied_colors, i, i + 2, GREEDY_COLORING);
    }
    for (ullong i = 0; i < num_vertices + 2; i++) occupied_colors[i] = 0;

    for (ullong i = 0; i < num_vertices; i++)
    {
        determineColorForVertex(graph, occupied_colors,
            additional_answers.degree_sequence[i].second, i + 1, LF_COLORING);
    }

    delete[] occupied_colors;
}

void handleTasks(Vertex* graph, AdditionalAnswers& additional_answers, const uint num_vertices) {

    // Calculate answer for task 1 (simultaneously sort vertices for task 6a)
    mergeSort(additional_answers.degree_sequence, 0, num_vertices - 1);

    // Calculate answers for tasks 2, 3, 4
    determineVertexFeatures(graph, additional_answers, num_vertices);

    // Calculate answers for tasks 5a, 5b
    allColors(graph, additional_answers, num_vertices);
}

void handleGraphAndTasks() {

    uint num_vertices;

    cin >> num_vertices;

    Vertex* graph = new Vertex[num_vertices];
    AdditionalAnswers additional_answers;
    additional_answers.degree_sequence = new pair<uint, uint>[num_vertices];

    loadGraph(graph, additional_answers, num_vertices);

    handleTasks(graph, additional_answers, num_vertices);
    printAnswers(graph, additional_answers, num_vertices);

    freeMemory(graph, additional_answers);
}

void handleGivenNumberOfGraphs(uint num_graphs) {

    for (uint i = 0; i < num_graphs; i++) handleGraphAndTasks();
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    uint num_graphs;

    cin >> num_graphs;
    handleGivenNumberOfGraphs(num_graphs);

    return 0;
}