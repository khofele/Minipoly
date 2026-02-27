#include <iostream>
#include <stdlib.h>

void aufgabeEins() {

	int fibo[20];

	fibo[0] = 0; fibo[1] = 1;	// die ersten zwei Zahlen manuell initialisieren und printen --> mit diesen wird dann begonnen zu rechnen
	printf("%i \n%i \n", fibo[0], fibo[1]);
	for (int i = 2; i < 20; i++) {

		fibo[i] = fibo[i-1] + fibo[i-2];
		printf("%i \n", fibo[i]);
	}
}

struct player {
	int iIndex;
	int iPosition;
	float fMoney;
	bool bIsSuspended;
};

struct field {
	char caName[15];
	int iFieldIndex;
	float fPrice;
	float fRent;
	int fRenovationAmount;
	bool bIsSpecial;
	player* ppOwner;
};

bool checkDebt(float fPlayerMoney) {

	if (fPlayerMoney < -1000000000.0f) {
		printf("Du bist jetzt broke af!\n");
		return true;
	}
	else {
		return false;
	}
}

void aufgabeZwei() {

	int iPlayerAmount = 0;
	int iDiceNumber = 0;
	int iCurrentPlayerIndex = 0;
	float fJackpot = 0.0f;
	struct player paPlayers[10];
	struct field faFields[8];
	bool bPlayerBroke = false;
	char cAnswer = 0;

	printf("Wie viele Spieler? \n");
	scanf_s(" %i", &iPlayerAmount);
	fflush(stdin);
	getchar();


	if (iPlayerAmount > 10) {
		printf("Zu viele Spieler!! \n");
	}
	else {
		for (int i = 0; i < iPlayerAmount; i++) {

			player player{ i, 0, 6000000.0f, false };
			paPlayers[i] = player;
		}

		field field0{ "Los", 0, 0, 0, 0, true}; // Los-Feld
		faFields[0] = field0;
		field field1{ "Cafeteria", 1, 1000000.0f, 100000.0f, 0, false}; // Kauffeld: Cafeteria
		faFields[1] = field1;
		field field2{ "LAN-Party", 2, 0, 0, 0, true }; // LAN-Party
		faFields[2] = field2;
		field field3{ "Mensa", 3, 2000000.0f, 200000.0f, 0, false}; // Kauffeld: Mensa
		faFields[3] = field3;
		field field4{ "Jackpot", 4, 0, 0, 0, true}; // Jackpot
		faFields[4] = field4;
		field field5{ "Parktheater", 5, 4000000.0f, 400000.0f, 0, false}; // Kauffeld: Parktheater
		faFields[5] = field5;
		field field6{ "Zur LAN-Party", 6, 0, 0, 0, true }; // Zur LAN
		faFields[6] = field6;
		field field7{ "Big Box", 7, 8000000.0f, 800000.0f, 0, false}; // Kauffeld: Bigbox
		faFields[7] = field7;

		while (!bPlayerBroke) {

			// Würfeln und Spieler bewegen
			iDiceNumber = rand() % 6 + 1;
			printf("Wuerfelzahl: %i \n", iDiceNumber);

			int iTempPosition = paPlayers[iCurrentPlayerIndex].iPosition;
			paPlayers[iCurrentPlayerIndex].iPosition = ((paPlayers[iCurrentPlayerIndex].iPosition + iDiceNumber) % 8);
			printf("Aktuelle Position: %i \n", paPlayers[iCurrentPlayerIndex].iPosition);

			// Über Los kommen --> nur wenn vorherige Position > aktueller Position und wenn nicht genau auf Los und wenn nicht Aussetzen muss (d.h. wenn bei LAN)
			if (iTempPosition > paPlayers[iCurrentPlayerIndex].iPosition && paPlayers[iCurrentPlayerIndex].iPosition != 0 && paPlayers[iCurrentPlayerIndex].bIsSuspended == false) {
				printf("Ueber Los gekommen! Erhalte 1 Million! \n");
				paPlayers[iCurrentPlayerIndex].fMoney += 1000000.0f;
			}

			field* pfCurrentField = &faFields[paPlayers[iCurrentPlayerIndex].iPosition];
			player* ppCurrentPlayer = &paPlayers[iCurrentPlayerIndex];

			printf("Aktuelles Feld: %s \n", pfCurrentField->caName);

			if (ppCurrentPlayer->bIsSuspended == true) {
				ppCurrentPlayer->bIsSuspended = false;
				printf("Spieler %i muss aussetzen!", iCurrentPlayerIndex+1);
				goto v;
			}

			printf("Aktueller Spieler: %i\n\n", iCurrentPlayerIndex+1);

			if (pfCurrentField->bIsSpecial == false) {
				if (pfCurrentField->ppOwner == NULL) {

					// Feld kaufen
					printf("Feld kaufen? Y/N \n");
					scanf_s(" %c", &cAnswer);
					fflush(stdin);

					if (tolower(cAnswer) == 'y') {
						pfCurrentField->ppOwner = ppCurrentPlayer;
						ppCurrentPlayer->fMoney -= pfCurrentField->fPrice;
						printf("Du hast Feld %i erworben! \n", pfCurrentField->iFieldIndex);
						printf("Geldstand: %f \n", ppCurrentPlayer->fMoney);

						// Schuldenprüfung
						bPlayerBroke = checkDebt(ppCurrentPlayer->fMoney);
					}
				}
				else if (pfCurrentField->ppOwner == ppCurrentPlayer) {

					// Feld renovieren
					printf("Feld renovieren? Y/N \n");
					scanf_s(" %c", &cAnswer);
					fflush(stdin);
					if (tolower(cAnswer) == 'y') {

						ppCurrentPlayer->fMoney -= pfCurrentField->fPrice;
						pfCurrentField->fRenovationAmount++;
						pfCurrentField->fRent += (((float)(1.0f/10.0f) * pfCurrentField->fPrice));
						printf("Du hast Feld %i zum %i. Mal renoviert! Die Miete beträgt nun %f! \n", pfCurrentField->iFieldIndex, pfCurrentField->fRenovationAmount, pfCurrentField->fRent);
						printf("Geldstand: %f \n", ppCurrentPlayer->fMoney);
						
						// Schuldenprüfung
						bPlayerBroke = checkDebt(ppCurrentPlayer->fMoney);
					}
					else {
						printf("Du hast Feld %i nicht renoviert! \n", pfCurrentField->iFieldIndex);
					}
				}
				else {

					// Miete zahlen
					printf("Miete zahlen!\n");
					pfCurrentField->ppOwner->fMoney += pfCurrentField->fRent;
					ppCurrentPlayer->fMoney -= pfCurrentField->fRent;
					printf("Du hast Miete %f für Feld %i gezahlt! \n", pfCurrentField->fRent, pfCurrentField->iFieldIndex);
					printf("Geldstand: %f \n", ppCurrentPlayer->fMoney);

					// Schuldenprüfung
					bPlayerBroke = checkDebt(ppCurrentPlayer->fMoney);
				}
			}
			else {
				switch (pfCurrentField->iFieldIndex) {
					case 0:
						printf("Genau auf Los! Erhalte 2 Millionen!\n");
						ppCurrentPlayer->fMoney += 2000000.0f;
						printf("Geldstand: %f \n", ppCurrentPlayer->fMoney);
						break;
					case 2:
						w:
						printf("Lan-Party! Zahle 100.000!\n");
						fJackpot += 100000.0f;
						ppCurrentPlayer->fMoney -= 100000.0f;
						ppCurrentPlayer->bIsSuspended = true;
						printf("Jackpot: %f \n", fJackpot);
						printf("Geldstand: %f \n", ppCurrentPlayer->fMoney);
						break;
					case 4:
						printf("Jackpot! Du erhältst %f Euro!\n", fJackpot);
						ppCurrentPlayer->fMoney += fJackpot;
						fJackpot = 0.0f;
						printf("Geldstand: %f \n", ppCurrentPlayer->fMoney);
						break;
					case 6:
						printf("Zur Lan-Party gehen!\n");
						ppCurrentPlayer->iPosition = 2;
						goto w;						
						break;
				}
			}
			printf("\n");
			v:
			// Nächster Spieler
			iCurrentPlayerIndex++;
			iCurrentPlayerIndex %= iPlayerAmount;
			getchar();
			printf("-------------------------------------------------------\n\n\n");
		}

		printf("Game Over!\n");
	}


}

int main()
{
	srand(time(NULL));

	int iRedo = 0;
	bool bRedo = true;
	bool bCheckEnd = true;

	while (bRedo) {
		//aufgabeEins();
		aufgabeZwei();

		bCheckEnd = true;

		while (bCheckEnd) {
			printf("End program? 1 yes, 0 no \n");
			scanf_s("%i", &iRedo);
			fflush(stdin);

			if (iRedo != 0 && iRedo != 1) {
				printf("Invalid input! Please enter 0 or 1! \n");
			}
			else if (iRedo == 1) {
				bRedo = false;
			}

			if (iRedo == 0 || iRedo == 1) {
				bCheckEnd = false;
			}
		}

		system("cls");
	}


	return 0;
}
