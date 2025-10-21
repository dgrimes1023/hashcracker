#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <mpi.h>

#include "hash_cracker.h"

const int bufsize = 256;

int debug = 0; // must be turned OFF for github grading

int main(int argc, char *argv[])
{
   int my_rank;            // my rank, CPU number
   int comm_sz;            // number of CPUs in the group
   char salt[bufsize];     // the salt used to generate the hash
   char hash[bufsize];     // the password hash we're trying to find
   char alphabet[bufsize]; // the alphabet that the passwords are taken from
   int password_length;    // how many characters are in the password
   int ix1;                // first password index to check
   int ix2;                // last password index to check
   int total_passwords;    // how many do we need to check?
   int my_answer_ix;       // the answer that I came up with
   int answer = -1;        // the best answer from anybody

   MPI_Init(NULL, NULL);
   MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
   MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);

   if ((argc == 2) && (strcmp(argv[1], "-d") == 0))
      ++debug;

   if (debug && my_rank == 0)
   {
      printf("Comm size: %d\n", comm_sz);
   }

   Get_input(my_rank, comm_sz, salt, hash, alphabet, &password_length);

   if (debug && my_rank == 0)
   {
      printf("Target hash: '%s'\n", hash);
      printf("Salt used: '%s'\n", salt);
      printf("Password alphabet: %s\n", alphabet);
      printf("Password Length: %d\n", password_length);
   }

   // Calculate total number of possible passwords
   total_passwords = power(strlen(alphabet), password_length);

   if (debug && my_rank == 0)
   {
      printf("Total passwords: %d\n", total_passwords);
      printf("Passwords per rank: %d\n", (total_passwords + comm_sz - 1) / comm_sz);
   }

   // Calculate work distribution
   int passwords_per_rank = (total_passwords + comm_sz - 1) / comm_sz;
   ix1 = my_rank * passwords_per_rank;
   ix2 = (my_rank + 1) * passwords_per_rank - 1;
   if (ix2 >= total_passwords)
      ix2 = total_passwords - 1;

   // Perform the search
   my_answer_ix = FindHash(my_rank, salt, hash, alphabet, password_length, ix1, ix2);

   if (debug)
      printf("CPU %d returns answer %d\n", my_rank, my_answer_ix);

   // Gather results from all processes
   MPI_Reduce(&my_answer_ix, &answer, 1, MPI_INT, MPI_MAX, 0, MPI_COMM_WORLD);

   // Print the result
   if (my_rank == 0)
   {
      if (answer >= 0)
      {
         char guess[bufsize];
         ix_to_password(alphabet, password_length, answer, guess);
         if (debug)
         {
            printf("Found Answer: %d (%s)\n", answer, guess);
         }
         else
         {
            printf("%d '%s'\n", answer, guess);
         }
      }
      else
      {
         printf("not found\n");
      }
   }

   MPI_Finalize();
   return 0;
}

void Get_input(int my_rank, int comm_sz, char *salt,
               char *hash, char *alphabet, int *ppwd_len)
{
   if (my_rank == 0)
   {
      int ret;
      if (isatty(0))
         fprintf(stderr, "Enter salt, hash, alphabet, and passwdlength\n");
      ret = scanf("%s %s %s %d", salt, hash, alphabet, ppwd_len);
      if (ret != 4)
      {
         fprintf(stderr, "Invalid arguments provided (%d)\n", ret);
         exit(0);
      }
   }

   MPI_Bcast(salt, bufsize, MPI_CHAR, 0, MPI_COMM_WORLD);
   MPI_Bcast(hash, bufsize, MPI_CHAR, 0, MPI_COMM_WORLD);
   MPI_Bcast(alphabet, bufsize, MPI_CHAR, 0, MPI_COMM_WORLD);
   MPI_Bcast(ppwd_len, 1, MPI_INT, 0, MPI_COMM_WORLD);
}

void ix_to_password(char *alphabet, int pwd_length, int ix, char *guess)
{
   int base = strlen(alphabet);
   for (int i = pwd_length - 1; i >= 0; i--)
   {
      guess[i] = alphabet[ix % base];
      ix /= base;
   }
   guess[pwd_length] = '\0';
}

int FindHash(int my_rank, char *salt, char *target_hash, char *alphabet,
             int pwd_length, int first_pwd_ix, int last_pwd_ix)
{
   char guess[pwd_length + 2];
   char hashbuffer[bufsize];

   for (int ix = first_pwd_ix; ix <= last_pwd_ix; ix++)
   {
      ix_to_password(alphabet, pwd_length, ix, guess);
      calculate_hash(hashbuffer, salt, guess);

      if (debug)
      {
         printf("%4d: %s\t\t'%s'\t\t'%s'\n", ix, guess, hashbuffer, target_hash);
      }

      if (strcmp(hashbuffer, target_hash) == 0)
      {
         return ix;
      }
   }
   return -1;
}