/*  Program #3: Six Degrees of Separations game.
 *  Usage:
 * (1) The user enters the expression: <filename> <debug_limit> <num_actors> [<first_name> <last_name> <max_degree> ]{num_actors}, where:
 *     - <filename> is the name of the file containing links between actors (i.e., pairs of actors playing in the same movie);
 *     - <debug_limit> is the maximum number of actors whose information must be printed out;
 *     - <num_actors> is the number of actors to process. For each of these actors, the user specifies the first name (<first_name>), the last name (<last_name>),
 *       and the maximum number of degrees of separations that need to be analyzed (<max_degree>).
 * (2) The program prints:
 *     - The total number of actors in the file;
 *     - For up to <debug_limit> actors, their list of co-actors;
 *     - For each specified actor, the list of actors at each degree of separation, up to <max_degree>.
 *
 *     Kareem Elkassem April 17, 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "actors.h"

int main(void) {
  char filename[100];   // string to hold the name of the file
  char firstname[100];    // string to hold the first name from input
  char lastname[100];   // string to hold the last name from input
  int maxdegree;    // integer of the maximum degree of separation from input
  int limit;    // integer for the limit of actors from the input
  int numactors;    // integer for the number of actors from input


  scanf("%s %d %d", filename, &limit, &numactors);    // scanning the file, limit and number of actors
  struct actor_list list;
  load_actor_list(&list,filename);    // calling function to load list of actors
  /* if limit is not zero it will print all of the actors according to what limit was entered */
  if (limit != 0) {
    print_actor_list(&list,limit);    // calling function to print the list of actors
  }
  /* if limit is 0 will only print out the degree of sepration */
  if (limit == 0) {
    printf("Actors list:: number of actors = %d\n", list.num_actors);   // printing out number of actors from list
    /* scans the names of actors and their max degree, for then number of actors that were scanned*/
    for (int i =0 ; i < numactors; i++) {
      scanf("%s %s %d", firstname, lastname,  &maxdegree);    // scan names and their max degree of separation
      separation(&list, firstname, lastname, maxdegree);    // call function to print the degree of separation
    }
  }
  return 0;
}