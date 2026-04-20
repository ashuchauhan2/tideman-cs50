
#include <cs50.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>

// Max number of candidates
#define MAX 9

// preferences[i][j] is number of voters who prefer i over j
int preferences[MAX][MAX];

// locked[i][j] means i is locked in over j
bool locked[MAX][MAX];

// Each pair has a winner, loser
typedef struct
{
    int winner;
    int loser;
} pair;

// Array of candidates
string candidates[MAX];
pair pairs[MAX * (MAX - 1) / 2];

int pair_count;
int candidate_count;

// Function prototypes
bool vote(int rank, string name, int ranks[]);
void record_preferences(int ranks[]);
void add_pairs(void);
void sort_pairs(void);
void lock_pairs(void);
void print_winner(void);
void swap(pair *x, pair *y);
void quicksort(pair array[], int length);
void quicksort_recursion(pair array[], int low, int high);
int partition(pair array[], int low, int high);
bool has_cycle(int original_winner, int current_node);

int main(int argc, string argv[])
{
    // Check for invalid usage
    if (argc < 2)
    {
        printf("Usage: tideman [candidate ...]\n");
        return 1;
    }

    // Populate array of candidates
    candidate_count = argc - 1;
    if (candidate_count > MAX)
    {
        printf("Maximum number of candidates is %i\n", MAX);
        return 2;
    }
    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i] = argv[i + 1];
    }

    // Clear graph of locked in pairs
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = 0; j < candidate_count; j++)
        {
            locked[i][j] = false;
        }
    }

    pair_count = 0;
    int voter_count = get_int("Number of voters: ");

    // Query for votes
    for (int i = 0; i < voter_count; i++)
    {
        // ranks[i] is voter's ith preference
        int ranks[candidate_count];

        // Query for each rank
        for (int j = 0; j < candidate_count; j++)
        {
            string name = get_string("Rank %i: ", j + 1);

            if (!vote(j, name, ranks))
            {
                printf("Invalid vote.\n");
                return 3;
            }
        }

        record_preferences(ranks);

        printf("\n");
    }

    add_pairs();
    sort_pairs();
    lock_pairs();
    print_winner();

    return 0;
}

// Update ranks given a new vote
bool vote(int rank, string name, int ranks[])
{
    // Iterate through candidates
    for (int i = 0; i < candidate_count; i++)
    {
        // If name is in candidates
        if (strcasecmp(name, candidates[i]) == 0)
        {
            // ranks[rank] is set to index of candidate so ranks[0] = 0 (alice = 0)
            ranks[rank] = i;
            return true;
        }
    }
    return false;
}

// Update preferences given one voter's ranks
void record_preferences(int ranks[])
{
    // Iterates through each row
    for (int i = 0; i < candidate_count - 1; i++)
    {
        // Iterates through each col starting at i + 1 so not itself
        for (int j = i + 1; j < candidate_count; j++)
        {
            // Increments the full row for ith ranked candidate
            preferences[ranks[i]][ranks[j]]++;
        }
    }
    return;
}

// Record pairs of candidates where one is preferred over the other
void add_pairs(void)
{
    // Create a temp pair to add to pairs[]
    pair new_pair;

    // Iterate through each row
    for (int i = 0; i < candidate_count - 1; i++)
    {
        // Iterate through each candidate in row starting at i+1 so we dont repeat checks
        // This checks each pair of candidates once which is all we need
        for (int j = i + 1; j < candidate_count; j++)
        {
            // Check if candidate i > j is pref
            if (preferences[i][j] > preferences[j][i])
            {
                new_pair.winner = i;
                new_pair.loser = j;
            }
            // Check if candidate j > i is preferred
            else if (preferences[j][i] > preferences[i][j])
            {
                new_pair.winner = j;
                new_pair.loser = i;
            }
            // Tie condition
            else
            {
                continue;
            }

            // Add to pairs[] unless tie, then continue will skip this
            pairs[pair_count] = new_pair;
            pair_count++;
        }
    }
    return;
}

// Sort pairs in decreasing order by strength of victory
// Strength = preferences[winner][loser]
void sort_pairs(void)
{
    quicksort(pairs, pair_count);
    return;
}

// Swap helper function for quick sort
void swap(pair *x, pair *y)
{
    pair tmp = *x;
    *x = *y;
    *y = tmp;
}

// Quick Sort implementation
void quicksort(pair array[], int length)
{
    quicksort_recursion(array, 0, length - 1);
    return;
}

void quicksort_recursion(pair array[], int low, int high)
{
    // Algorithm stops when !(low < high)
    if (low < high)
    {
        // Setting pivot index as an integer
        int pivot_index = partition(array, low, high);

        // Left portion of array
        quicksort_recursion(array, low, pivot_index - 1);

        // Right portion of array
        quicksort_recursion(array, pivot_index + 1, high);
    }

    return;
}

int partition(pair array[], int low, int high)
{
    // Pivot value is the final pair in array
    int pivot_value = preferences[array[high].winner][array[high].loser];

    // Setting i to initial starting pos
    // this is a pointer which points to the low value
    int i = low;

    // Iterate through array starting at j
    // J is a pointer which points to a high value
    // Iterate through pairs until we find value where j <= i
    // 2 pointers where j++ each iteration, and i++ only if j <= i
    for (int j = low; j < high; j++)
    {
        // If condition for swap, this will be from preferences[winner][loser]
        if (preferences[array[j].winner][array[j].loser] >= pivot_value)
        {
            // Do the swap
            swap(&array[i], &array[j]);
            i++;
        }
    }

    // swap final i position with j which will be the final element in array
    swap(&array[i], &array[high]);

    return i;
}

void lock_pairs(void)
{

    for (int i = 0; i < pair_count; i++)
    {
        if (!has_cycle(pairs[i].winner, pairs[i].loser))
        {
            locked[pairs[i].winner][pairs[i].loser] = true;
        }
    }

    return;
}

bool has_cycle(int original_winner, int current_node)
{
    // base case - og winner == loser - cycle
    if (current_node == original_winner)
    {
        return true;
    }

    // loop through each candidate
    for (int i = 0; i < candidate_count; i++)
    {
        if (locked[current_node][i] == true)
        {
            // recursive call to check og winner with next
            // candidate in locked graph
            if (has_cycle(original_winner, i))
            {
                return true;
            }
        }
    }

    return false;
}

// Print the winner of the election
void print_winner(void)
{
    // Iterate through each candidate to find the source
    for (int i = 0; i < candidate_count; i++)
    {
        bool is_source = true;

        // Check if any other candidate 'j' is locked over candidate 'i'
        for (int j = 0; j < candidate_count; j++)
        {
            // locked[j][i] represents candidate j's row and candidate i's column
            if (locked[j][i] == true)
            {
                // Someone locked over them, so they cannot be the source
                is_source = false;
                break;
            }
        }

        // If the entire column was false, is_source remains true
        if (is_source)
        {
            printf("%s\n", candidates[i]);
            return;
        }
    }

    return;
}
