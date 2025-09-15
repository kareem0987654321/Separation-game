/* ECE 209, Spring 2025
* Six degrees of separation game (c file)
*/

#include "actors.h"
/* organizes a list of actors in alphabetical order*/
void insertactor(struct actor **head, struct actor *newactor) {
  struct actor **current = head;
  while (*current) {
    int lastcheck = strcmp(newactor -> lastname, (*current) -> lastname);
    int firstcheck = strcmp(newactor -> firstname, (*current) -> firstname);
    if (lastcheck < 0 || (lastcheck == 0 && firstcheck < 0)) {
      break;
    }
    current = &(*current) -> next;
  }
  newactor -> next = *current;
  *current = newactor;
}
/* organizes a list of co-actors in alphabetical order */
void insertcoactor(struct coactor **head, struct coactor * newcoactor) {
  struct coactor **current = head;
  while (*current) {
    int colastcheck = strcmp(newcoactor -> colastname, (*current) -> colastname);
    int cofirstcheck = strcmp(newcoactor -> cofirstname, (*current) -> cofirstname);
    if (colastcheck < 0 || (colastcheck == 0 && cofirstcheck < 0)) {
      break;
    }
    current = &(*current) -> next;
  }
  newcoactor -> next = *current;
  *current = newcoactor;
}
/* given the list and the name of the target actor, checks if the actor is already in the given list*/
int member(struct actor *list, struct actor *targetactor) {
  while (list) {
    if (strcmp(list -> firstname, targetactor -> firstname) == 0 && strcmp(list -> lastname, targetactor -> lastname) ==0) {
      return 1;
    }
    list = list -> next;
  }
  return 0;
}
/* given the head of the list, and the first/last name it checks if a co-actor is already in a list */
int comember(struct actor *head, const char *firstname, const char *lastname){
  struct coactor * current = head;
  while (current != NULL) {
    if (strcmp(current -> cofirstname, firstname) == 0 && strcmp(current -> colastname, lastname) == 0) {
      return 1;
    }
    current = current -> next;
  }
  return 0;
}

struct actor *new_actor(const char *firstname, const char *lastname) {

  struct actor *p = malloc(sizeof(struct actor));
  p -> firstname = malloc(strlen(firstname) + 1);
  strcpy(p -> firstname, firstname);

  p -> lastname = malloc(strlen(lastname) + 1);
  strcpy(p -> lastname, lastname);

  p -> coactors = NULL;
  p -> next = NULL;
  p -> num_coactors = 0;

  return p;
}

struct actor *lookup(struct actor_list *list, const char *firstname, const char *lastname) {
  struct actor *p = list -> head;
  struct actor *previous = NULL;
  while (p != NULL) {
    int lastnamecheck = strcmp(lastname, p -> lastname);
    if (lastnamecheck == 0) {
      int firstnamecheck = strcmp(firstname, p -> firstname);
      if (firstnamecheck == 0) {
        return p;
      }
      else if (firstnamecheck < 0) {
        break;
      }
    }
    else if (lastnamecheck < 0) {
      break;
    }
    previous = p;
    p = p -> next;
  }
  struct actor *newactor = malloc(sizeof(struct actor));
  newactor -> firstname = malloc(strlen(firstname) + 1);
  newactor -> lastname = malloc(strlen(lastname) + 1);
  strcpy(newactor -> firstname, firstname);
  strcpy(newactor -> lastname, lastname);
  newactor -> coactors = NULL;
  newactor -> num_coactors = 0;
  newactor -> next = p;
  if (previous == NULL) {
    list -> head = newactor;
  }else {
    previous -> next = newactor;
  }
  list -> num_actors++;

  return newactor;
}

void print_actor_list(struct actor_list *list, int limit) {\
  printf("Actors list:: number of actors = %d\n", list -> num_actors);
  struct actor *current = list -> head;
  int count = 0;

    while (current != NULL && (limit == -1 || count < limit)){
      printf("%s %s:: %d co-actors", current -> firstname, current -> lastname, current -> num_coactors);
      if (current -> num_coactors >0) {
        printf(" - ");
        struct coactor *p = current -> coactors;
        while (p != NULL){
          printf("%s %s", p -> cofirstname, p -> colastname);
          if (p -> next != NULL) {
            printf(",");
          }
          p = p -> next;
        }
      }
      printf("\n");
      current = current -> next;
      count++;
    }
}
void load_actor_list(struct actor_list *list, const char *filename) {
  FILE *file = fopen(filename, "r");
  if (!file) {
    printf("did not open");
    return;
  }
  char line[500];
  char firstname1[50];
  char lastname1[50];
  char firstname2[50];
  char lastname2[50];
  while (fgets(line, sizeof(line),file)) {
    sscanf(line, "%s %s %s %s", firstname1, lastname1, firstname2, lastname2);
    struct actor *firstactor = lookup(list, firstname1, lastname1);
    struct actor *secactor = lookup(list, firstname2, lastname2);

    if (!comember(firstactor, firstname2, lastname2)) {
      struct coactor *addcoactor = malloc(sizeof(struct coactor));
      addcoactor -> cofirstname = malloc(strlen(firstname2) + 1);
      addcoactor -> colastname = malloc(strlen(lastname2) +1);
      strcpy(addcoactor -> cofirstname, firstname2);
      strcpy(addcoactor -> colastname, lastname2);
      addcoactor -> next = NULL;

      insertcoactor(&firstactor -> coactors, addcoactor);
      firstactor -> num_coactors++;
    }
    if (!comember(secactor, firstname1, lastname1)) {
      struct coactor *addcoactor = malloc(sizeof(struct coactor));
      addcoactor -> cofirstname = malloc(strlen(firstname1) + 1);
      addcoactor -> colastname = malloc(strlen(lastname1) +1);
      strcpy(addcoactor -> cofirstname, firstname1);
      strcpy(addcoactor -> colastname, lastname1);
      addcoactor -> next = NULL;

      insertcoactor(&secactor -> coactors, addcoactor);
      secactor -> num_coactors++;
    }
  }

  fclose(file);
}



void separation(struct actor_list *list, const char *firstname, const char *lastname, unsigned max_degree) {
  struct actor *first = lookup(list, firstname, lastname);
  printf("Degree of separations for %s %s (max degree = %d)\n", firstname, lastname, max_degree);

  struct actor *actorsfound = NULL;
  struct actor *currentdegree = NULL;
  struct actor *nextdegree = NULL;

  struct actor *add = new_actor(first -> firstname, first -> lastname);
  add -> next = currentdegree;
  currentdegree = add;

  add = new_actor(first -> firstname, first -> lastname);
  add -> next = actorsfound;
  actorsfound = add;

  for (int i = 1; i <= max_degree; ++i) {
    nextdegree = NULL;
    for (struct actor *a = currentdegree; a != NULL; a = a -> next) {
      struct actor *mainactor = lookup(list, a -> firstname, a -> lastname);
      for (struct coactor *b = mainactor -> coactors; b != NULL; b = b -> next) {
        struct actor *coact = lookup(list, b -> cofirstname, b -> colastname);

        if (coact && !member(actorsfound, coact)) {
          struct actor *insert = new_actor(coact -> firstname, coact -> lastname);
          insertactor(&nextdegree, insert);

          struct actor *insert2 = new_actor(coact -> firstname, coact -> lastname);
          insert2 -> next = actorsfound;
          actorsfound = insert2;

        }
      }
    }
    if (nextdegree != NULL) {
      printf("[%d] ", i);
      struct actor *print = nextdegree;
      while (print) {
        printf("%s %s", print -> firstname, print -> lastname);
        if (print -> next) {
          printf(", ");
        }
        print = print -> next;
      }
      printf("\n");
      currentdegree = nextdegree;
    }
  }
}