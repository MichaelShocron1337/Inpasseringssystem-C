#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>



struct person
  {
    char namn [20];
    int access;
  };

void skrivUt(struct person p)
{
  printf("Personens namn: %s\n Access: %d \n", p.namn, p.access);
}

void skrivAlla(struct person lista[], int *plats)
{
  printf("Du har valt att se hela listan: \n");
  for(int i = 0; i < *plats; i++)
  {
    if(lista[i].namn[0] != '\0')
    {
      skrivUt(lista[i]);
    }
  }
}

void gåVidare()
{
  int c;
  while((c=getchar())!= '\n' && c != EOF)
  {

  }
  printf("Tryck ENTER för att gå vidare \n");
  getchar();
}

int intKontroll()
{
  printf("Ange ett heltal: \n");
  int a;
  while(1)
  {
    if(scanf("%d", &a) != 1)
    {
      printf("Du har inte angivit ett tal, testa igen! \n");
      int c;
      while((c = getchar()) != '\n' && c != EOF)
      {

      }
      continue;
    }
    break;
  }
  return a;
}

struct person* laggTill(struct person *lista, int *längd, int *plats)
{
  printf("Ange antal du vill lägga till: \n");
  int antal = intKontroll();
  printf("Angivet antal: %d \n", antal);
  *längd = *längd + antal;
  lista = realloc(lista, *längd*sizeof(struct person));
  for(int i = *plats; i < *längd; i++)
  {
    printf("Ange personens namn: \n");
    //Ingen särskild kontroll då om företag vill ange siffror istället för namn ska det kunna gå
    scanf("%19s", &lista[i].namn);
    printf("Har personen Access? Ange med 1 för Access, 0 för EJ Access \n");
    int access;
    while(1)
    {
      access = intKontroll();
      if(access != 1 && access != 0)
      // Dubbla kontroll, 1:a för int, 2:a för access range
      {
        printf("Du har inte angivit ett korrekt tal! \n");
        printf("1 för Access, 0 för EJ Access! \n");
        int c;
        while((c = getchar()) != '\n' && c != EOF)
        {

        }
        continue;
      }
      break;
    }
    lista[i].access = access;
  }
  printf("Lägg till funktion = KLAR \n");
  *plats= *plats + antal;
  return lista;
}

struct person* removeUser(struct person *lista, int *längd, int *plats)
{
  printf("Du har valt att ta bort en anvädnare \n");
  printf("Du kommer nu se hela listan \n");
  for(int i = 0; i < *längd; i++)
  {
    printf("Index: %d. Personens namn: %s \n", i, lista[i].namn);
  }
  printf("Välj vilken index du vill ta bort \n");
  int index;
  while(1)
  {
    index = intKontroll();
    if(index >= *längd || index < 0)
    // Samma här, kontroll av int, sedan range inom längden
    {
      printf("Talet du har valt är inte med i listan, testa igen! \n");
      int c;
      while((c = getchar())!= '\n' && c != EOF)
      {

      }
      continue;
    }
    break;
  }
  *lista[index].namn = '\0';
   lista[index].access = 0;
   printf("Index: %d har tagits bort! \n", index);
}

void openDoor()
{
  printf("Du har valt Remote open door. Dörren är nu öppen. Lampen är: GRÖN \n");
}

void fakeTest(struct person lista[], int längd, int plats)
{
  printf("Du har valt att köra en fake test \n");
  printf("Du kommer nu få se hela listan, välj vilken index du vill kontrollera: \n");
  for(int i = 0; i < längd; i++)
  {
    if(lista[i].namn[0] != '\0')
    {
      printf("Index: %d, Personens namn: %s \n", i, lista[i].namn);
    }
  }
  int index;
  while(1)
  {
    index = intKontroll();
    printf("DEBUGG: Index: %d, och Längd är: %d \n", index, längd);
    // av någon konstig anledning så funkade inte programmet
    // blev tipsad om att testa en printf DEBUGG vilket funkade sjukt nog!
    if(index < 0 || index >= längd)
    {
      printf("Du angav ett index som inte finns med på listan, testa igen! \n");
      int c;
      while((c = getchar())!= '\n' && c != EOF)
      {

      }
      continue;
    }
    break;
  }
  if(lista[index].namn[0] == '\0')
  {
    printf("Denna index finns inte kvar längre! \n");
  }
  if(lista[index].access == 1)
  {
    printf("Index %d har Access, Lampan är: GRÖN \n", index);
  }
  else
  {
    printf("Index %d har EJ Access, Lampan är: RÖD \n", index);
  }
  char svar;
  printf("Vill du kontrollera en annan användare? Y/N \n");
  scanf(" %c", &svar);
  if(svar == 'y' || svar == 'Y')
  {
    fakeTest(lista, längd, plats);
  }
  

}



int main(void)
{
 
  int plastser = 3;
  int längd = 3;
  struct person *lista = malloc(längd*sizeof(struct person));
  lista[0].access = 1;
  strcpy(lista[0].namn, "Michael");
  lista[1].access = 0;
  strcpy(lista[1].namn, "Kerstin");
  lista[2].access = 1;
  strcpy(lista[2].namn, "Sebastian");

  

  
  int val;
  int kor = 1;
  while(kor)
  {
    printf("Välkommen till IOT25 Passeringssystem \n");
    printf("Nedan kommer du få olika val, tryck på det alternativ som du önskar göra \n");
    printf("Välj [1] för Remote open door \n");
    printf("Välj [2] Lista på alla kort \n");
    printf("Välj [3] för att lägga till nya kort \n");
    printf("Välj [4] för att ta bort kort \n");
    printf("Välj [5] för att köra en Fake test \n");
    printf("Välj [6] för att avsluta programmet \n");
    scanf("%d", &val);

  switch(val)
  {
    case 1:
    openDoor();
    gåVidare();
    break;
    
    case 2:
    skrivAlla(lista, &plastser);
    gåVidare();
    break;

    case 3:
    laggTill(lista,&längd,&plastser);
    gåVidare();
    break;

    case 4:
    removeUser(lista, &längd, &plastser);
    gåVidare();
    break;

    case 5:
    fakeTest(lista, längd, plastser);
    gåVidare;
    break;

    case 6:
    printf("Du har valt att avsluta programmet! \n");
    kor = 0;

    default:
    printf("Du angav inget vettigt... Testa igen! \n");
    gåVidare();
    break;


  }

  }

}