#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include "Structs.h"
#include "BST.h"
#include "Queue.h"
#include "linked_list.h"
#define ALOC_ERROR "allocation faild!\n"

//defenition if an enum.
typedef enum Type { ID, NAME, DISTANCE }Type;

//deffinition of pointer to function
typedef Station* (*searchfuncs)(Station*, void*);

void loadfiles(BST_Station* given_statio_bst, BST_Car* given_car_bst, PortList* given_port_list);
void updateFiles(BST_Car* given_car_bst, BST_Station* given_station_bst);


int countLines(FILE* file);
Car* searchCar(tCar* car_root, int licence_num);

Station* SearchStationById(Station* given_tree, void* given_id);
Station* SearchStationByName(Station* given_tree, void* given_name);
Station* SearchStationByDistance(Station* given_tree, void* given_cords);
Station* searchStation(Type searcing_type, BST_Station* given_tree, void* genric);
// genric is the data that the user will give like id , namd, cords and we will process it 

int main()
{
	//declaring pointer so the function can load the data into tham.
	BST_Station* station_bst = CreateEmptyBST_Station();
	BST_Car* car_bst = CreateEmptyBST_Car();
	PortList* portList = createEmptyList();
	loadfiles(station_bst, car_bst, portList);
	/*Station* temp = SearchStationById(station_bst->root_station, 518);*///working
	/*Station* temp = SearchStationByName(station_bst->root_station, "Ashdod South");*/ //working
	Cord test = { 32.08,34.77 };
	Station* temp = SearchStationByDistance(station_bst->root_station, &test);
	temp = searchStation(DISTANCE, station_bst, &test);
	int count = 0;
	updateFiles(car_bst, station_bst);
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
Car* searchCar(tCar* car_root, char licence_num[])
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
			return SearchStationById(given_tree->right, temp_id);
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
			return SearchStationById(given_tree->left, temp_id);
		}
		return given_tree;
	}
	else
	{
		printf("We cant find the given_id! \n");
		return NULL;
	}


}

// search a station with a given name
Station* SearchStationByName(Station* given_tree, void* given_name)
{
	char* temp_name = *(char*)(given_name);

	if (strcmp(given_tree->name, temp_name) == 0)
	{
		return given_tree;

	}




	if (given_tree->right != NULL &&
		strcmp(given_tree->right->name, temp_name) == 0)
	{
		return given_tree->right;

	}
	else
	{
		return SearchStationByName(given_tree->right, temp_name);
	}
	return given_tree;


	if (given_tree->left != NULL &&
		strcmp(given_tree->left->name, temp_name) == 0)
	{
		return given_tree->left;

	}
	else
	{
		return SearchStationByName(given_tree->left, temp_name);
	}
	return given_tree;



	printf("We cant find the given_name! \n");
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
	searchfuncs func_arr[3] = { SearchStationByDistance,SearchStationById,SearchStationByName };
	Station* to_return = NULL;

	switch (searcing_type)
	{
	case ID:
		to_return = func_arr[1](given_tree->root_station, genric);

		break;
	case NAME:
		to_return = func_arr[2](given_tree->root_station, genric);
		break;
	case DISTANCE:
		to_return = func_arr[0](given_tree->root_station, genric);
		break;
	};
	return to_return;
}

// load the data structure with the data from the given files.
void loadfiles(BST_Station* given_station_bst, BST_Car* given_car_bst, PortList* given_port_list)
{

	//cars
	FILE* file_car = fopen("Cars.txt", "r");
	if (file_car == NULL)
	{
		printf("failed to open file\n");
		exit(1);
	}


	char buffer[256];//the amount of chars in the header line
	int car_count = countLines(file_car);
	rewind(file_car);
	fgets(buffer, sizeof(buffer), file_car);

	Car* car = (Car*)malloc(sizeof(Car) * (car_count - 1));
	if (car == NULL)
	{
		printf(ALOC_ERROR);
		exit(1);
	}

	//create an dynamic array to hold all the station ids
	int* car_stationIDs = (int*)calloc((car_count - 1), sizeof(int));
	if (car_stationIDs == NULL)
	{
		printf(ALOC_ERROR);
		exit(1);
	}

	char line[1024];//storing the data we collect from a line
	int i = 0;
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

		token = strtok(NULL, ",");
		car[i].pPort = (Port*)calloc(1, sizeof(Port));
		if (car[i].pPort == NULL)
		{
			printf(ALOC_ERROR);
			exit(1);
		}
		car[i].pPort->num = atoi(token);

		token = strtok(NULL, ",");
		car[i].inQueue = atoi(token);

		// what i did here is i give the car root pointer a pointer and not a value,
		//so the car_root dosent change itself it juts change whice pointer it point to. 
		given_car_bst->car_root = insartToBST_Car(given_car_bst->car_root, &car[i]);

		i++;
	}
	fclose(file_car);




	//port 
	FILE* file_port = fopen("Ports.txt", "r");
	if (file_port == NULL)
	{
		printf("failed to open file! \n");
		exit(1);
	}

	buffer[256];
	int  port_count = countLines(file_port);// counting the ports and leaving the pointer in the end of the file 
	rewind(file_port);//will return the pointer to the start of the file
	fgets(buffer, sizeof(buffer), file_port);//skips the first line

	Port* port = (Port*)malloc(sizeof(Port) * (port_count - 1));
	if (port == NULL)
	{
		printf(ALOC_ERROR);
		exit(1);
	}


	int* port_stationIDs = (int*)calloc((port_count - 1), sizeof(int));
	if (port_stationIDs == NULL)
	{
		printf(ALOC_ERROR);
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
		port[i].p2car = (Car*)malloc(sizeof(Car));
		if (port[i].p2car == NULL)
		{
			printf(ALOC_ERROR);
			exit(1);
		}
		strcpy(port[i].p2car->nLicense, token);
		//attempting to use the searchCar func if needed
		// not sure i need to use this at a time like this.
		//this is too early for the use of this function beacuse its not the first helper method 
		//we were asked to implement.
		if (strcmp(port[i].p2car->nLicense, "-1") == 0)
		{
			port[i].p2car = NULL;
			given_port_list = addtoList(given_port_list, &port[i]);
			i++;
			continue;
		}
		port[i].p2car = searchCar(given_car_bst->car_root, port[i].p2car->nLicense);

		given_port_list = addtoList(given_port_list, &port[i]);
		i++;
	}
	fclose(file_port);

	//station
	FILE* file_station = fopen("Stations.txt", "r");
	if (file_station == NULL)
	{
		printf("failed to open file! \n");
		exit(1);
	}

	buffer[256];
	int station_count = countLines(file_station);//counts the stations

	rewind(file_station);
	fgets(buffer, sizeof(buffer), file_station); // skip the first row in the file

	Station* station = (Station*)malloc(sizeof(Station) * (station_count - 1));
	if (station == NULL)
	{
		printf(ALOC_ERROR);
		exit(1);
	}

	line[1024];//storing the data we collect from a line
	i = 0;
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
			printf(ALOC_ERROR);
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
			printf(ALOC_ERROR);
			exit(1);
		}
		station[i].portsList = createEmptyList();//creates a list and insart it
		station[i].nCars = 0;
		station[i].carQueue = makeEmptyQueue();//creates a q and insart it
		station[i].right = NULL;
		station[i].left = NULL;
		i++;

	}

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
	FILE* stations_file = fopen("Stations_test.txt", "w+");
	if (stations_file == NULL)
	{
		printf("failed to open file\n");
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
	Station* temp_station = given_station_bst->root_station;
	int flag = 1;
	fprintf(stations_file, "ID,StationName,NumOfPorts,CoordX,CoordY \n");

	while (flag != 0)
	{
		// ive formeted the print to be like this: ID,StationName,NumOfPorts,CoordX,CoordY
		fprintf(stations_file, "%d,%s,%d,%.2f,%.2f \n"
			, temp_station->id, temp_station->name, temp_station->nPorts, temp_station->coordinates.x, temp_station->coordinates.y);
		if (temp_station->left != NULL)
		{
			temp_station = temp_station->left;
			continue;
		}

		if (temp_station->right != NULL)
		{
			temp_station = temp_station->right;
			continue;
		}
		flag = 0;
	}
	fclose(stations_file);

	FILE* port_file = fopen("Ports_test.txt", "w+");
	if (port_file == NULL)
	{
		printf("failed to open file\n");
		exit(1); // exit(1) says to the OS something went wrong.
	}
	//this is the first line in the file.
	fprintf(port_file, "StationID,PortNumber,PortType,Status,Year,Month,Day,Hour,Min,CarLicense \n");

	temp_station = given_station_bst->root_station;
	Port* temp_port = temp_station->portsList->head;
	flag = 1;
	while (flag != 0)
	{
		if (temp_port != NULL)
		{
			fprintf(port_file, "%d,%d,", temp_station->id, temp_port->num);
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
		if (temp_station->left != NULL)
		{
			temp_station = temp_station->left;
			temp_port = temp_station->portsList->head;
			continue;
		}

		if (temp_station->right != NULL)
		{
			temp_station = temp_station->right;
			temp_port = temp_station->portsList->head;
			continue;
		}
		flag = 0;
	}
	fclose(port_file);


	
	FILE* car_file = fopen("cars_test.txt", "w+");
	if (car_file == NULL)
	{
		printf("failed to open file\n");
		exit(1); // exit(1) says to the OS something went wrong.
	}

	// need to update the temp_station to point back to the first station in the tree. 
	temp_station = given_station_bst->root_station;
	tCar* temp_car = given_car_bst->car_root;

	while (temp_car != NULL)
	{
		fprintf(car_file, "%s,",temp_car->car->nLicense);
		if (temp_car->car->portType == FAST)
			fprintf(car_file, "FAST,");
		else if (temp_car->car->portType == MID)
			fprintf(car_file, "MID,");
		else
			fprintf(car_file, "SLOW,");
			fprintf(car_file, "%.2f,", temp_car->car->TotalPayed);
			// make sure to understand that pport points to a port that is inside a list 
			// of a station. make sure to understand that NULL means that the car
			// is waiting to charge right now, but is still in the station
			if (temp_car->car->pPort == NULL)
			{
				
			}
			
		

			
	}


	
		
	
	
	


}
