#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <ctype.h>
#include "Structs.h"
#include "BST.h"
#include "Queue.h"
#include "linked_list.h"


//defenition if an enum.
typedef enum Type { ID, NAME, DISTANCE }Type;
//definiton of an enum to identify error codes.
typedef enum ErrorCode { ALOC_ERR, OPEN_FILE_ERR, STATION_SEARCH_ERR, CAR_SEARCH_ERR, USER_INPUT_ERROR }ErrorCode;
//deffinition of pointer to function
typedef Station* (*searchfuncs)(Station*, void*);


void loadfiles(BST_Station* given_station_bst, BST_Car* given_car_bst, PortList* given_port_list);
void updateFiles(BST_Car* given_car_bst, BST_Station* given_station_bst);
void assignCar2port(Car* given_car, Port* given_port);
void displayError(ErrorCode code);
void Menu();
void LocNearSt(BST_Station* root);
void Chargecar(BST_Station* root_station, BST_Car* root_car);

int countLines(FILE* file);
Car* searchCar(tCar* car_root, char* licence_num);


Station* SearchStationById(Station* given_tree, void* given_id);
Station* SearchStationByName(Station* given_tree, void* given_name);
Station* SearchStationByDistance(Station* given_tree, void* given_cords);
Station* searchStation(Type searcing_type, BST_Station* given_tree, void* genric);
// genric is the data that the user will give like id , namd, cords and we will process it 

int main()
{
	BST_Station* given_station_bst = CreateEmptyBST_Station();
	BST_Car* given_car_bst = CreateEmptyBST_Car();
	PortList* given_port_list = createEmptyList();
	loadfiles(given_station_bst, given_car_bst, given_port_list);
	Menu();
	int choice = 0;
	/*scanf("%d", &choice);*/
	// need to implement the functions for the menu and than
	// go and put it in a pointer to function array.
	Chargecar(given_station_bst, given_car_bst);


	return 0;
}



// countint the amount of lines in the given file.
int countLines(FILE* file)
{
	int count = 0;
	char buffer[1024];
	while (fgets(buffer, sizeof(buffer), file) != NULL)
	{
		count++;
	}
	return count;
}

// will search a car in a car_bst
Car* searchCar(tCar* car_root, char* licence_num)
{


	Car* temp = NULL;
	if (!isBST_Car_empty(car_root))
	{


		temp = searchCar(car_root->left, licence_num);
		if (temp)
		{
			return temp;
		}
		if (strcmp(car_root->car->nLicense, licence_num) == 0)
		{
			printf("We found the right car! \n");
			return car_root->car;

		}

		temp = searchCar(car_root->right, licence_num);
		if (temp)
		{
			return temp;
		}
		if (strcmp(car_root->car->nLicense, licence_num) == 0)
		{
			printf("We found the right car! \n");

			return car_root->car;
		}


		return temp;
	}
	return NULL;
}

// search a station with a given id
Station* SearchStationById(Station* given_tree, void* given_id)
{
	int temp_id = (*(int*)given_id);

	if (given_tree->id == temp_id)
	{
		return given_tree;

	}


	if (given_tree->id < temp_id)
	{
		if (given_tree->right != NULL &&
			given_tree->right->id == temp_id)
		{
			return given_tree->right;

		}
		else
		{
			return SearchStationById(given_tree->right, given_id);
		}
		return given_tree;
	}
	else if (given_tree->id > temp_id)
	{
		if (given_tree->left != NULL &&
			given_tree->left->id == temp_id)
		{
			return given_tree->left;

		}
		else
		{
			return SearchStationById(given_tree->left, given_id);
		}
		return given_tree;
	}
	else
	{
		printf("We cant find the station! \n");
		return NULL;
	}


}

// search a station with a given name
Station* SearchStationByName(Station* given_tree, void* given_name)
{
	char* temp_name = (char*)(given_name);

	if (given_tree != NULL)
	{
		if (strcmp(given_tree->name, temp_name) == 0)
		{
			return given_tree;

		}
	}





	if (given_tree->right != NULL &&
		strcmp(given_tree->right->name, temp_name) == 0)
	{
		return given_tree->right;

	}
	else
	{
		return SearchStationByName(given_tree->right, given_name);
	}
	return given_tree;


	if (given_tree->left != NULL &&
		strcmp(given_tree->left->name, temp_name) == 0)
	{
		return given_tree->left;

	}
	else
	{
		return SearchStationByName(given_tree->left, given_name);
	}
	return given_tree;



	printf("We cant find the station! \n");
	return NULL;



}

// searching a station with a given distance
Station* SearchStationByDistance(Station* given_tree, void* given_cords)
{
	float distance_root = 0.0;
	float distance_left = 0.0;
	float distance_right = 0.0;
	float distance_temp = 0.0;
	Station* temp = given_tree;
	Cord* given_temp = ((Cord*)given_cords);

	if (isBST_Station_empty(temp))
	{
		return NULL;
	}

	if (given_tree->left != NULL)
	{
		SearchStationByDistance(temp->left, given_cords);
		distance_temp = sqrtf(pow((temp->coordinates.x - (*(given_temp)).x), 2) + pow((temp->coordinates.y - (*(given_temp)).y), 2));
		distance_root = sqrtf(pow((given_tree->coordinates.x - (*(given_temp)).x), 2) + pow((given_tree->coordinates.y - (*(given_temp)).y), 2));
		// if you are in the right sub tree it means the current root didnt have a left.

		if (given_tree->left != NULL)
			distance_left = sqrtf(pow((given_tree->left->coordinates.x - (*(given_temp)).x), 2) + pow((given_tree->left->coordinates.y - (*(given_temp)).y), 2));

		else if (given_tree->right != NULL)
			distance_right = sqrtf(pow((given_tree->right->coordinates.x - (*(given_temp)).x), 2) + pow((given_tree->right->coordinates.y - (*(given_temp)).y), 2));

		if (distance_right == 0.0)
		{
			if (distance_temp < distance_left)
			{
				if (distance_temp < distance_root)
					return temp;
			}
			if (distance_left < distance_root)
			{
				return given_tree->left;
			}
			else
				return given_tree;

		}
		//in case we dont have a left node
		if (distance_left == 0.0)
		{
			if (distance_temp < distance_right)
			{
				if (distance_temp < distance_root)
					return temp;
			}
			if (distance_right < distance_root)
			{
				return given_tree->right;
			}
			else
				return given_tree;
		}
	}

	else if (given_tree->right != NULL)
	{
		//make sure to understand the whan you pass temp->right 
		// it will become the given_tree in the function

		temp = SearchStationByDistance(temp->right, given_cords);
		distance_temp = sqrtf(pow((temp->coordinates.x - (*(Cord*)given_cords).x), 2) + pow((temp->coordinates.y - (*(Cord*)given_cords).y), 2));
		distance_root = sqrtf(pow((given_tree->coordinates.x - (*(Cord*)given_cords).x), 2) + pow((given_tree->coordinates.y - (*(Cord*)given_cords).y), 2));
		// if you are in the right sub tree it means the current root didnt have a left.

		if (given_tree->left != NULL)
			distance_left = sqrtf(pow((given_tree->left->coordinates.x - (*(Cord*)given_cords).x), 2) + pow((given_tree->left->coordinates.y - (*(Cord*)given_cords).y), 2));

		else if (given_tree->right != NULL)
			distance_right = sqrtf(pow((given_tree->right->coordinates.x - (*(Cord*)given_cords).x), 2) + pow((given_tree->right->coordinates.y - (*(Cord*)given_cords).y), 2));

		if (distance_right == 0.0)
		{
			if (distance_temp < distance_left)
			{
				if (distance_temp < distance_root)
					return temp;
			}
			if (distance_left < distance_root)
			{
				return given_tree->left;
			}
			else
				return given_tree;

		}
		//in case we dont have a left node
		if (distance_left == 0.0)
		{
			if (distance_temp < distance_right)
			{
				if (distance_temp < distance_root)
					return temp;
			}
			if (distance_right < distance_root)
			{
				return given_tree->right;
			}
			else
				return given_tree;
		}
	}
	return given_tree;
}

/*this function will use an array of function pointers
it will allow searching by name/id/disatance between the displacement of the
user to the station, the implementation will be used with a array of functions*/
Station* searchStation(Type searcing_type, BST_Station* given_tree, void* genric)
{
	searchfuncs func_arr[3] = { SearchStationById,SearchStationByName,SearchStationByDistance };
	Station* to_return = NULL;

	switch (searcing_type)
	{
	case ID:
		to_return = func_arr[0](given_tree->root_station, genric);
		break;
	case NAME:
		to_return = func_arr[1](given_tree->root_station, genric);
		break;
	case DISTANCE:
		to_return = func_arr[2](given_tree->root_station, genric);
		break;
	};
	return to_return;
}

void displayError(ErrorCode code)
{


	switch (code)
	{
	case ALOC_ERR:
		printf("allocation faild!\n");
		return;
	case OPEN_FILE_ERR:
		printf("failed to open file! \n");
		return;
	case STATION_SEARCH_ERR:
		printf("We cant find the given_station! \n");
		return;
	case CAR_SEARCH_ERR:
		printf("cant find the given_car! \n");
		return;
	case USER_INPUT_ERROR:
		printf("user delivered invalid data!\n");
		return;
	}
}

// takes a car and a port and assign tham to each other. compare between the array_license and the car Nlicense
void assignCar2port(Car* given_car, Port* given_port)
{

	time_t now = time(NULL); // get the time now.
	struct tm* local = localtime(&now); // convert it to local calendar time


	if (given_car->pPort->num == 0)
	{
		given_car->pPort = given_port;
		given_car->inQueue = 0;
		given_car->pPort->status = 1;
		//using time.h lib to gatch the current time and apply it to the 
		// time variables
		given_car->pPort->tin.Min = local->tm_min;
		given_car->pPort->tin.Hour = local->tm_hour;
		given_car->pPort->tin.Day = local->tm_mday;
		given_car->pPort->tin.Month = local->tm_mon + 1;//starts at 0 for january,and decamber is 11 so to correct it i add 1 +1 
		// the year value here is the amount of years since 1900 to our time, whice means, 2026-1900 = 126, 
		// and for us to have it be the currect year like 2026 we need to add 1900 to 126 = 2026. next year it wouldbe 127 + 1900 = 2027
		given_car->pPort->tin.Year = local->tm_year + 1900;
		return;
	}

	else if (strcmp(given_port->p2car->nLicense, "") == 0)
	{
		given_port->p2car = given_car;
		given_port->status = 1;
		given_port->tin.Min = local->tm_min;
		given_port->tin.Hour = local->tm_hour;
		given_port->tin.Day = local->tm_mday;
		given_port->tin.Month = local->tm_mon + 1;
		given_port->tin.Year = local->tm_year + 1900;
		return;
	}

	else
		return;
}

// load the data structure with the data from the given files.
void loadfiles(BST_Station* given_station_bst, BST_Car* given_car_bst, PortList* given_port_list)
{


	//station
	FILE* file_station = fopen("Stations.txt", "r");
	if (file_station == NULL)
	{
		displayError(OPEN_FILE_ERR);
		exit(1);
	}

	char buffer[256];
	int station_count = countLines(file_station);//counts the stations

	rewind(file_station);
	fgets(buffer, sizeof(buffer), file_station); // skip the first row in the file

	Station* station = (Station*)malloc(sizeof(Station) * (station_count - 1));
	if (station == NULL)
	{
		displayError(ALOC_ERR);
		exit(1);
	}

	char line[1024];//storing the data we collect from a line
	int i = 0;
	while (fgets(line, sizeof(line), file_station) != NULL)
	{

		char* token = strtok(line, ",");

		station[i].id = atoi(token); //takes a string and cast it into an int.

		token = strtok(NULL, ",");//moves the pointer to the name of the station
		station[i].name = (char*)malloc(strlen(token) + 1);
		//we are dong malloc(strlan) beacuse we need to allocate each letter in
		//the string a bye in memory.
		//if you would have done malloc(sizeof(char*)) u would get 4 bytes
		// beacuse the size of a pointer is 4 bytes in memory (or 8 depends on the OS 32bit vs 64 bit)
		if (station[i].name == NULL)
		{
			displayError(ALOC_ERR);
			exit(1);

		}
		strcpy(station[i].name, token);

		token = strtok(NULL, ",");
		station[i].nPorts = atoi(token);

		token = strtok(NULL, ",");
		double tmp_x = strtod(token, NULL);
		station[i].coordinates.x = tmp_x;

		token = strtok(NULL, ",");
		double tmp_y = strtod(token, NULL);
		station[i].coordinates.y = tmp_y;

		station[i].portsList = (PortList*)malloc(sizeof(PortList));
		if (station[i].portsList == NULL)
		{
			displayError(ALOC_ERR);
			exit(1);
		}
		station[i].portsList = createEmptyList();//creates a list and insart it
		station[i].nCars = 0;
		station[i].carQueue = makeEmptyQueue();//creates a q and insart it
		station[i].right = NULL;
		station[i].left = NULL;
		i++;

	}

	//port 
	FILE* file_port = fopen("Ports.txt", "r");
	if (file_port == NULL)
	{
		displayError(OPEN_FILE_ERR);
		exit(1);
	}

	buffer[256];
	int  port_count = countLines(file_port);// counting the ports and leaving the pointer in the end of the file 
	rewind(file_port);//will return the pointer to the start of the file
	fgets(buffer, sizeof(buffer), file_port);//skips the first line

	Port* port = (Port*)malloc(sizeof(Port) * (port_count - 1));
	if (port == NULL)
	{
		displayError(ALOC_ERR);
		exit(1);
	}
	//an array of strings size 9 chars each, its a an array of pointers.
	//youll need to allocate memory for each string inside the while loop.
	//previosly on here i had malloc((port_count - 1) + sizeof(char*)) which 
	//allocates not enough space for all the string i needed, while i needed 96
	//i had 28, i need to * the two in the malloc to get enough bites for all the strings.
	char** port_p2car_license = (char*)malloc((port_count - 1) * sizeof(char*));
	if (port_p2car_license == NULL)
	{
		displayError(ALOC_ERR);
		exit(1);
	}

	int* port_stationIDs = (int*)calloc((port_count - 1), sizeof(int));
	if (port_stationIDs == NULL)
	{
		displayError(ALOC_ERR);
		exit(1);
	}

	line[1024];//storing the data we collect from a line
	i = 0;
	while (fgets(line, sizeof(line), file_port) != NULL)
	{

		char* token = strtok(line, ",");
		port_stationIDs[i] = atoi(token);

		token = strtok(NULL, ",");
		port[i].num = atoi(token);

		token = strtok(NULL, ",");
		if (strcmp(token, "FAST") == 0)
		{
			port[i].portType = FAST;
		}
		else if (strcmp(token, "MID") == 0)
		{
			port[i].portType = MID;
		}
		else
		{
			port[i].portType = SLOW;
		}

		token = strtok(NULL, ",");
		port[i].status = atoi(token);

		token = strtok(NULL, ",");
		port[i].tin.Year = atoi(token);

		token = strtok(NULL, ",");
		port[i].tin.Month = atoi(token);

		token = strtok(NULL, ",");
		port[i].tin.Day = atoi(token);

		token = strtok(NULL, ",");
		port[i].tin.Hour = atoi(token);

		token = strtok(NULL, ",");
		port[i].tin.Min = atoi(token);

		token = strtok(NULL, "\n");
		port[i].p2car = (Car*)calloc(1, sizeof(Car));
		if (port[i].p2car == NULL)
		{
			displayError(ALOC_ERR);
			exit(1);
		}
		//in here we allocate memoery for each of the strings beacuse we used a ** whice is an array of pointers
		//firstly we allocated memoery for the whole array, and now we allocate memoery
		//for each string indivigualy
		port_p2car_license[i] = (char*)malloc(9 * sizeof(char));
		if (port_p2car_license[i] == NULL)
		{
			displayError(ALOC_ERR);
			exit(1);
		}
		//storing the licence numbers in order of first car need to have the first port in port[i],
		// type of behaviuor.
		strcpy(port_p2car_license[i], token);
		i++;
	}


	//cars
	FILE* file_car = fopen("Cars.txt", "r");
	if (file_car == NULL)
	{
		displayError(OPEN_FILE_ERR);
		exit(1);
	}


	buffer[256];//the amount of chars in the header line
	int car_count = countLines(file_car);
	rewind(file_car);
	fgets(buffer, sizeof(buffer), file_car);

	Car* car = (Car*)malloc(sizeof(Car) * (car_count - 1));
	if (car == NULL)
	{
		displayError(ALOC_ERR);
		exit(1);
	}

	//create an dynamic array to hold all the station ids
	int* car_stationIDs = (int*)calloc((car_count - 1), sizeof(int));
	if (car_stationIDs == NULL)
	{
		displayError(ALOC_ERR);
		exit(1);
	}

	line[1024];//storing the data we collect from a line
	i = 0;
	while (fgets(line, sizeof(line), file_car) != NULL)
	{
		char* token;
		token = strtok(line, ",");
		strcpy(car[i].nLicense, token);

		token = strtok(NULL, ",");//forwarding the token to the next field
		//strcmp return 0 if it finds a match, 1 otherwise.
		if (strcmp(token, "FAST") == 0)
		{
			car[i].portType = FAST;
		}
		else if (strcmp(token, "MID") == 0)
		{
			car[i].portType = MID;
		}
		else
		{
			car[i].portType = SLOW;
		}

		token = strtok(NULL, ",");
		double TotalPayed = strtod(token, NULL);//converting to double
		car[i].TotalPayed = TotalPayed;

		token = strtok(NULL, ",");
		car_stationIDs[i] = atoi(token);

		// in here we see that we use calloc which allocates memro for a poiner
		// to port but assign NULL to all of its fields. so there is a place for a 
		// port there but its all empty from actuel port.
		token = strtok(NULL, ",");
		car[i].pPort = (Port*)calloc(1, sizeof(Port));
		if (car[i].pPort == NULL)
		{
			displayError(ALOC_ERR);
			exit(1);
		}
		car[i].pPort->num = atoi(token);

		token = strtok(NULL, ",");
		car[i].inQueue = atoi(token);

		i++;
	}


	// we can go and assign cars to ports here beacuse we removed the dependency 
	// with them. and i can do it with cars[i] and port[i]. i just need to make sure
	// i dont go over board with the i beacuse there can be a way of having way too many
	// cars or ports for the other one, so make sure not to go out of index for any array.
	for (int i = 0; i < car_count - 1; i++)
	{
		for (int j = 0; j < port_count - 1; j++)
		{	// make sure to understand this is an element 
			// in the array whice is a pointer (string), and not the array iteslf.
			if (strcmp(car[i].nLicense, port_p2car_license[j]) == 0)
			{
				assignCar2port(&car[i], &port[j]);

			}
		}
	}// while i test i see in the file Cars_test.txt a repetting car and reppiting 
	// data, i suspect its comming from this func. 

	// what i did here is i give the car root pointer a pointer and not a value,
	//so the car_root dosent change itself it juts change whice pointer it point to. 
	for (int i = 0; i < car_count - 1; i++)
	{
		given_car_bst->car_root = insartToBST_Car(given_car_bst->car_root, &car[i]);
	}

	//inserting ports
	for (int i = 0; i < port_count - 1; i++)
	{
		// look at that like if the car licence at point i is -1 than the ports p2car
		// in the corresponding point in port[i] will be null and than we insert it to the list.
		if (strcmp(port_p2car_license[i], "-1") == 0)
		{
			port[i].p2car = NULL;
			given_port_list = addtoList(given_port_list, &port[i]);
			continue;
		}

		given_port_list = addtoList(given_port_list, &port[i]);
	}


	// using the station ids in the port file to attatch each port to the right 
	// station it is assosiated with
	for (int p = 0; p < port_count - 1; p++)
	{
		for (int s = 0; s < station_count - 1; s++)
		{
			if (station[s].id == port_stationIDs[p])//add  the port if the station id is matched
			{
				if (isportinList(station[s].portsList, &port[p]))
				{
					break;
				}
				station[s].portsList = addtoList(station[s].portsList, &port[p]);
			}
		}
	}
	// using the station ids in the car file to attatch each car to the right 
	// station it is assosiated with
	for (int c = 0; c < car_count - 1; c++)
	{
		for (int s = 0; s < station_count - 1; s++)
		{
			if (station[s].id == car_stationIDs[c])
			{
				station[s].carQueue = inQueue(station[s].carQueue, &car[c]);
			}
		}
	}

	for (int i = 0; i < station_count - 1; i++) {
		//add to the tree the stations
		given_station_bst->root_station = insartToBST_Station(given_station_bst->root_station, &station[i]);
	}

	// remamber to close the files whan we are finished with them.
	fclose(file_car);
	fclose(file_port);
	fclose(file_station);
}

// update the files in the project with data from the data base
void updateFiles(BST_Car* given_car_bst, BST_Station* given_station_bst)
{
	// whan we open with r+ make sure to understand that the content of the file
	//dosent get deleted.
	FILE* stations_file = fopen("Stations.txt", "w+");
	if (stations_file == NULL)
	{
		displayError(OPEN_FILE_ERR);
		exit(1);
	}

	// with this we set up a  buffer for later, counting how many lines there are in the file
	//and than return the marker of the file to the start of the file.
	char buffer[256];//the amount of chars in the header line
	fgets(buffer, sizeof(buffer), stations_file); // this will skip the first line in the file.

	// right after here we want to start and write, and overwrite the data that is in the 
	// current file, i need also to treverse the tree and count how many nodes it has at the moment
	// after that ill use a while loop and ll fpritf its data to the file.
	// ill need this line: ID,StationName,NumOfPorts,CoordX,CoordY
	Station* curr_station = given_station_bst->root_station;
	int flag = 1;
	fprintf(stations_file, "ID,StationName,NumOfPorts,CoordX,CoordY \n");

	while (flag != 0)
	{
		// ive formeted the print to be like this: ID,StationName,NumOfPorts,CoordX,CoordY
		fprintf(stations_file, "%d,%s,%d,%.2f,%.2f \n"
			, curr_station->id, curr_station->name, curr_station->nPorts, curr_station->coordinates.x, curr_station->coordinates.y);
		if (curr_station->left != NULL)
		{
			curr_station = curr_station->left;
			continue;
		}

		if (curr_station->right != NULL)
		{
			curr_station = curr_station->right;
			continue;
		}
		flag = 0;
	}


	FILE* port_file = fopen("Ports.txt", "w+");
	if (port_file == NULL)
	{
		displayError(OPEN_FILE_ERR);
		exit(1); // exit(1) says to the OS something went wrong.
	}
	//this is the first line in the file.
	fprintf(port_file, "StationID,PortNumber,PortType,Status,Year,Month,Day,Hour,Min,CarLicense \n");

	curr_station = given_station_bst->root_station;
	Port* temp_port = curr_station->portsList->head;
	flag = 1;
	while (flag != 0)
	{
		if (temp_port != NULL)
		{
			fprintf(port_file, "%d,%d,", curr_station->id, temp_port->num);
			if (temp_port->portType == FAST)
				fprintf(port_file, "FAST");
			else if (temp_port->portType == MID)
				fprintf(port_file, "MID");
			else
				fprintf(port_file, "SLOW");
			fprintf(port_file, ",%d,%d,%d,%d,%d,%d,",
				temp_port->status, temp_port->tin.Year, temp_port->tin.Month, temp_port->tin.Day
				, temp_port->tin.Hour, temp_port->tin.Min);
			if (temp_port->p2car->nLicense == NULL)
			{
				fprintf(port_file, "-1 \n");
			}
			else
				fprintf(port_file, "%s \n", temp_port->p2car->nLicense);
			temp_port = temp_port->next;
			continue;
		}
		if (curr_station->left != NULL)
		{
			curr_station = curr_station->left;
			temp_port = curr_station->portsList->head;
			continue;
		}

		if (curr_station->right != NULL)
		{
			curr_station = curr_station->right;
			temp_port = curr_station->portsList->head;
			continue;
		}
		flag = 0;
	}




	FILE* car_file = fopen("Cars.txt", "w+");
	if (car_file == NULL)
	{
		displayError(OPEN_FILE_ERR);
		exit(1); // exit(1) says to the OS something went wrong.
	}

	//this is the first line in the file.
	fprintf(car_file, "License,PortType,TotalPayed,StationID,PortNumber,InQueue\n");

	// need to update the curr_station to point back to the first station in the tree. 
	curr_station = given_station_bst->root_station;
	tCar* curr_car = given_car_bst->car_root;
	tCar* previous_car = curr_car;
	Station* previous_station = NULL;
	flag = 1;

	// for the station tree i used a reguller in order travarsle and for the car tree i used morris travarsel. 
	while (curr_car != NULL)
	{
		while (curr_station != NULL)
		{

			if (curr_station->left != NULL)
			{
				curr_station = curr_station->left;
				continue;
			}

			if (isInQueue(curr_station->carQueue, curr_car->car->nLicense))
			{
				fprintf(car_file, "%s,", curr_car->car->nLicense);
				if (curr_car->car->portType == FAST)
					fprintf(car_file, "FAST,");
				else if (curr_car->car->portType == MID)
					fprintf(car_file, "MID,");
				else
					fprintf(car_file, "SLOW,");
				fprintf(car_file, "%.2f,", curr_car->car->TotalPayed);
				fprintf(car_file, "%d,", curr_station->id);
				if (curr_car->car->pPort != NULL)
				{
					fprintf(car_file, "%d,%d\n"
						, curr_car->car->pPort->num, curr_car->car->inQueue);
					curr_station = given_station_bst->root_station;
					break;
				}
				fprintf(car_file, "0,%d\n", curr_car->car->inQueue);
				curr_station = given_station_bst->root_station;
				break;
			}

			if (curr_station->right != NULL)
			{
				curr_station = curr_station->right;
				continue;
			}
			fprintf(car_file, "%s,", curr_car->car->nLicense);
			if (curr_car->car->portType == FAST)
				fprintf(car_file, "FAST,");
			else if (curr_car->car->portType == MID)
				fprintf(car_file, "MID,");
			else
				fprintf(car_file, "SLOW,");
			fprintf(car_file, "%.2f,", curr_car->car->TotalPayed);
			fprintf(car_file, "0,0,0\n");
			break;
		}
		// we will now restart the station pointer.
		curr_station = given_station_bst->root_station;


		//for the car bst we will use the morris travarsel
		if (curr_car->left == NULL)
		{
			curr_car = curr_car->right;
		}
		else
		{
			previous_car = curr_car->left;
			while (previous_car->right != NULL && previous_car->right != curr_car)
			{
				previous_car = previous_car->right;
			}

			if (previous_car->right == NULL)
			{
				previous_car->right = curr_car;
				curr_car = curr_car->left;
			}
			else
			{
				previous_car->right = NULL;
				curr_car = curr_car->right;
			}
		}


	}

	fclose(stations_file);
	fclose(port_file);
	fclose(car_file);


}

//just a  function that prints the menu
void Menu()
{
	printf("\n========= Menu =========\n"
		"\n1.Locate nearest station\n"
		"2.Charge car\n"
		"3.Check car status\n"
		"4.Stop charge\n"
		"5.Display all stations\n"
		"6.Display cars at station\n"
		"7.Report of stations' statistics\n"
		"8.Display Top customers\n"
		"9.Add new port\n"
		"10.Realese Charging Ports\n"
		"11.Remove out of order ports\n"
		"12.Remove customer\n"
		"13.Close station\n"
		"0.Exit System\n"
		"Enter your choice: \n");
}
//use search station by distance. will ask the user for x y cords and will find the
//closest statio, and will print the deatiles of the station.
void LocNearSt(BST_Station* root)
{
	Cord temp = { 0.0,0.0 };
	printf("Enter curr location cords: ");
	// this way we validate the input we get from the user for the cords
	if (scanf("%.2lf,%.2lf", &temp.x, &temp.y) != 2)
	{
		printf("User didnt give the right formet for the cords! \n");
		exit(1);
	}
	Station* temp_station = SearchStationByDistance(root, &temp);
	float distance = sqrtf(pow((temp.y - temp_station->coordinates.y), 2) + pow((temp.x - temp_station->coordinates.x), 2));
	Port* temp_port = temp_station->portsList->head;
	PortList* temp_list = createEmptyList();
	carNode* temp_Car = temp_station->carQueue->front;
	int active_ports = 1; //we start from 1 beacuse we are pointing to the first of every port in the list
	int taken_ports = 1;
	int cars_inline = 1;
	while (temp_port != NULL)
	{
		if (temp_port->status == 2)
		{
			active_ports++;
			addtoList(temp_list, temp_port);
			temp_port->next;
		}
		else if (temp_port->portType == 1)
		{
			taken_ports++;
			addtoList(temp_list, temp_port);
			temp_port->next;
		}
	}
	while (temp_Car != NULL)
	{
		cars_inline++;
		temp_Car = temp_Car->next;
	}

	printf("the id of the station: %d\n"
		"the name of the station: % s\n"
		"the distance from the sation: %lf \n"
		"amount of active ports: %d\n"
		, temp_station->id, temp_station->name, distance, active_ports);
	printf("the type of ports:\n");
	temp_port = temp_list->head;
	while (temp_port != NULL)
	{
		if (temp_port->portType == FAST)
			printf("FAST,");
		else if (temp_port->portType == MID)
			printf("MID,");
		else
			printf("SLOW,");
		temp_port = temp_port->next;
	}
	printf("amount of taken ports at the moment: %d\n", taken_ports);
	printf("amount of cars in line: %d\n", cars_inline);
}

//the func will take car numbers and id of the station and 
void Chargecar(BST_Station* root_station, BST_Car* root_car)
{
	char temp_buffer[256];
	char temp_license_number[9] = "";// will host the license, 8 numbers and 1 more for \0
	char ch;
	char car_number[9];
	char car_type[4];
	double car_payment = 0.0;
	int err = 0;
	char c;
	int flag = 1;
	int i = 0;
	int no_alpha = 0;
	printf("Enter the License number for the requested car: \n");
	fgets(temp_buffer, sizeof(temp_buffer), stdin);
	strcpy(temp_license_number, temp_buffer);

	// will validate the number_license 
	while (flag == 1)
	{
		// we chack to see if there is a letter inside the number_license.
		if (isalpha(temp_license_number[i])) // using a func from the ctype lib
		{
			displayError(USER_INPUT_ERROR);
			printf("try again\nEnter the License number for the requested car: \n");
			while ((ch = getchar()) != '\n' && ch != EOF) {}// clearing the buffer.
			fgets(temp_license_number, sizeof(temp_license_number), stdin);
			temp_license_number[strcspn(temp_license_number, "\n")] = 0; // we reset the \n that we get from the user pressing enter.
			i++;
			continue;
		}
		else
			no_alpha = 1;

		if (i == strlen(temp_license_number) && no_alpha == 1)
		{
			//we can break out of the loop cause the string is ok and have no letters in it

			flag = 0;
		}
	}
	// clear the buffer beacuse we need to clear it if we dont go into ^ loop.
	while ((ch = getchar()) != '\n' && ch != EOF) {}


	Car* temp_car = searchCar(root_car->car_root, temp_license_number);
	if (temp_car == NULL)
	{
		// we will need to check the user input efficiently.
		printf("Beacuse the car is not in the car_BST\n"
			"we will now create the car and get it into the car_BST.\n");
		temp_car = (Car*)malloc(sizeof(Car));
		if (temp_car == NULL)
		{
			displayError(ALOC_ERR);
			exit(1);
		}

		printf("Enter the Number License for the car: \n");
		fgets(temp_buffer, sizeof(temp_buffer), stdin);
		strcpy(car_number, temp_buffer);

		//validate the licencse number
		flag = 1;
		i = 0;
		no_alpha = 0;
		while (flag == 1)
		{
			if (isalpha(car_number[i]))
			{
				displayError(USER_INPUT_ERROR);
				printf("try again\nEnter the License number for the requested car: \n");
				while ((ch = getchar()) != '\n' && ch != EOF) {}// clearing the buffer.
				fgets(temp_buffer, sizeof(temp_buffer), stdin);
				strcpy(temp_license_number, temp_buffer);
				temp_license_number[strcspn(temp_license_number, "\n")] = 0; // we reset the \n that we get from the user pressing enter.
				i++;
				continue;
			}
			else
				no_alpha = 1;

			if (i == strlen(temp_license_number) && no_alpha == 1)
			{
				//we can break out of the loop cause the string is ok and have no letters in it

				flag = 0;
			}

		}

		printf("Enter the port type for the car: FAST/MID/SLOW\n");
		fgets(temp_buffer, sizeof(temp_buffer), stdin);
		strcpy(car_type, temp_buffer);


		if (strcmp(car_type, "FAST") == 0)
		{
			temp_car->portType = FAST;
		}
		else if (strcmp(car_type, "MID") == 0)
		{
			temp_car->portType = MID;
		}
		else if (strcmp(car_type, "SLOW"))
		{
			temp_car->portType = SLOW;
		}
		else
		{
			displayError(USER_INPUT_ERROR);
			printf("try again\nEnter the License number for the requested car: \n");
			while ((ch = getchar()) != '\n' && ch != EOF) {}// clearing the buffer.
			fgets(temp_license_number, sizeof(temp_license_number), stdin);
			temp_license_number[strcspn(temp_license_number, "\n")] = 0; // we reset the \n that we get from the user pressing enter.
		}

		printf("Enter the amount the that was payed: \n");
		fgets(temp_buffer, sizeof(temp_buffer), stdin);
		car_payment = stod(temp_buffer);//converts to a double from string
		

		temp_car->pPort = (Port*)malloc(sizeof(Port));
		if (temp_car->pPort == NULL)
		{
			displayError(ALOC_ERR);
			exit(1);
		}
		temp_car->pPort = NULL;
		temp_car->inQueue = 1;
	}

	int temp_id_station = 0;
	int choice = 0;
	// need to take in the station id or the station name.
	// ill give the user the choice for the identification of the station.
	// remamber thet fgets is for strings


	flag = 1;
	while (flag != 0)
	{
		printf("Which way you want to identify the station?: 0 - id , 1 - name\n");
		if (scanf("%d", &choice) != 1)
		{
			displayError(USER_INPUT_ERROR);
			return;
		}
		while ((ch = getchar()) != '\n' && ch != EOF) {} // cleared the buffer
		switch (choice)
		{
		case 0:
			printf("Which station you want to search for by id: \n");
			while (scanf("%3d", &temp_id_station) != 1)//chaking if the user provided valid input.
			{
				displayError(USER_INPUT_ERROR);
				while ((ch = getchar()) != '\n' && ch != EOF) {}// clearing the buffer.
				printf("Which station you want to search for by id: \n");
			}
			while ((ch = getchar()) != '\n' && ch != EOF) {} // cleared the buffer.

			Station* temp_station = searchStation(ID, root_station, &temp_id_station);
			if (temp_station == NULL)
			{
				displayError(STATION_SEARCH_ERR);
				return;
			}

			Port* temp_port = temp_station->portsList->head;
			while (temp_port != NULL)
			{
				if (temp_port->portType == temp_car->portType && temp_port->status == 2)
				{
					assignCar2port(temp_car, temp_port);
					return;
				}
				temp_port = temp_port->next;
			}
			printf("Couldnt find a corresponding port to the requested car,"
				"queue the car back in line! \n");
			temp_station->carQueue = inQueue(temp_station->carQueue, temp_car);
			return;
		case 1:
		{
			char temp_name_station[256];
			int temp = 0;
			printf("Which station you want to search by name: \n");
			fgets(temp_name_station, sizeof(temp_name_station), stdin);// takeing input from the user.
			//fgets takes an input from the user but it includes \n , and we need to delete that \n
			//from the string. so we use strcspn to locate the index of the \n in the string and replace it.
			temp_name_station[strcspn(temp_name_station, "\n")] = 0;

			//the func searches for the first occurrence of any of the specified
			// characters and returna pointer to that position in the string.
			//so if its != NULL than we found a number inside our name and its invlid.
			while (strpbrk(temp_name_station, "0123456789") != NULL)
			{
				//there is no need to clear the buffer here, as long as the 
				//user didnt input more than 256 characters. 
				printf("Invalid input was given! \n");
				printf("Enter which station you want to search for again: \n");
				fgets(temp_name_station, sizeof(temp_name_station), stdin);
				temp_name_station[strcspn(temp_name_station, "\n")] = 0;
			}


			Station* temp_station = searchStation(NAME, root_station, temp_name_station);
			if (temp_station == NULL)
			{
				displayError(STATION_SEARCH_ERR);
				return;
			}

			Port* temp_port = temp_station->portsList->head;
			while (temp_port != NULL)
			{
				if (temp_port->portType == temp_car->portType && temp_port->status == 2)
				{
					assignCar2port(temp_car, temp_port);
					return;
				}
				temp_port = temp_port->next;
			}
			printf("Couldnt find a corresponding port to the requested car,"
				"queueing the car back in line! \n");
			temp_station->carQueue = inQueue(temp_station->carQueue, temp_car);
			flag = 0;
			return;
		}

		default:
			printf("The user didnt pick from the avilable options! \n");

		}

	}


	//// by id
	//if (choice == 0)
	//{
	//	printf("Which station you want to search for by id: \n");
	//	while (scanf("%3d", &temp_id_station) != 1)//chaking if the user provided valid input.
	//	{
	//		displayError(USER_INPUT_ERROR);
	//		while ((ch = getchar()) != '\n' && ch != EOF) {}// clearing the buffer.

	//	}
	//	while ((ch = getchar()) != '\n' && ch != EOF) {} // cleared the buffer.

	//	Station* temp_station = searchStation(ID,root_station,&temp_id_station);
	//	if (temp_station == NULL)
	//	{
	//		displayError(STATION_SEARCH_ERR);
	//		return;
	//	}

	//	Port* temp_port = temp_station->portsList->head;
	//	while (temp_port != NULL)
	//	{
	//		if (temp_port->portType == temp_car->portType && temp_port->status == 2)
	//		{
	//			assignCar2port(temp_car, temp_port);
	//			return;
	//		}
	//		temp_port = temp_port->next;
	//	}
	//	printf("Couldnt find a corresponding port to the requested car,"
	//		"queue the car back in line! \n");
	//	temp_station->carQueue = inQueue(temp_station->carQueue, temp_car);
	//	return;
	//}

	//by name
	//else if (choice == 1)
	//{
	//	char buffer[256];// a buffer to be big enough to handle any name we throw at it.
	//	int temp = 0;
	//	printf("Which station you want to search by name: \n");
	//	fgets(buffer, sizeof(buffer), stdin);// takeing input from the user.
	//	
	//	//the func searches for the first occurrence of any of the specified
	//	// characters and returna pointer to that position in the string.
	//	//so if its != NULL than we found a number inside our name and its invlid.
	//	while (strpbrk(buffer,"0123456789") != NULL)
	//	{
	//		//there is no need to clear the buffer here, as long as the 
	//		//user didnt input more than 256 characters. 
	//		printf("Invalid input was given! \n");
	//		printf("Enter which station you want to search for again: \n");
	//		fgets(buffer, sizeof(buffer), stdin);
	//	}
	//	

	//	Station* temp_station = searchStation(NAME, root_station, temp_name_station);
	//	if (temp_station == NULL)
	//	{
	//		displayError(STATION_SEARCH_ERR);
	//		return;
	//	}

	//	Port* temp_port = temp_station->portsList->head;
	//	while (temp_port != NULL)
	//	{
	//		if (temp_port->portType == temp_car->portType && temp_port->status == 2)
	//		{
	//			assignCar2port(temp_car, temp_port);
	//			return;
	//		}
	//		temp_port = temp_port->next;
	//	}
	//	printf("Couldnt find a corresponding port to the requested car,"
	//		"queueint the car back in line! \n");
	//	temp_station->carQueue = inQueue(temp_station->carQueue, temp_car);
	//	return;

	//}
	//else 
	//{
	//	printf("The user didnt pick from the avilable options! \n");

	//}
}
