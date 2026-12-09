#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>

#define QUANT_LANGS 3
#define QUANT_MODELOS 2
#define QUANT_OPT_EXTERIOR 4
#define QUANT_RIMS 3
#define QUANT_COLORS 4
#define QUANT_WINDOWS 2
#define QUANT_OPT_INTERIOR 4
#define QUANT_SEATS 3
#define QUANT_RADIO 3
#define QUANT_DASHBOARD 2
#define QUANT_OPT_EXTRAS 3
#define QUANT_KIT 2
#define QUANT_MOTOR 3

//estrutura das opçoes
typedef struct
{
    int id;
    const char *option;
    bool isAvailable;
    int price;
} Option;

// Define a estrutura Car para armazenar as informações do carro configurado
typedef struct
{
    Option model;
    Option color;
    Option rims;
    Option windows;
    Option seats;
    Option radio;
    Option dashboard;
    Option kit;
    Option motor;
    int price;
} Car;


Option langs[QUANT_LANGS] = {{1, "PT", true}, {2, "ENG", true}, {3, "Quit", true}};

int currentSelection = 0;

// id, quantidade, preço, prazo
// stock de cores
int colorStock[4][4] = {
    {1, 0, 0, 10},   // Black hawk
    {2, 2, 0, 10},   // Atlantic blue
    {3, 2, 0, 10},   // Polar white
    {4, 0, 1000, 10} // Apex green
};
// stock de jantes
int rimStock[3][4] = {
    {1, 2, 0, 25},   // Default
    {2, 2, 700, 25}, // Launch edition
    {3, 2, 1000, 25} // japan racing
};
// stock de janelas
int windowStock[2][4] = {
    {1, 0, 0, 30},  // Regular
    {2, 2, 500, 30} // Tinted
};

// stock de bancos
int seatStock[3][4] = {
    {1, 0, 0, 25},   // Default
    {2, 2, 200, 25}, // Leather seats
    {3, 2, 1000, 25} // Alcantara Bucket seats
};

// stock de Radios
int radioStock[3][4] = {
    {1, 0, 0, 25},   // Default
    {2, 2, 100, 25}, //2DIN Radio
    {3, 2, 300, 25}  // Android Auto/CarPlay
};

// stock de dashboards
int dashboardStock[2][4] = {
    {1, 2, 0, 25},   // Default
    {2, 2, 1000, 25} // Sport
};

int kitStock[2][4] = {
    {1,2,0,35},     //Default
    {2,2,1000,35}  //Sport Package +1000€
};

int motorStock[3][4] = {
    {1,2,0,35},    // Default 1.6L Diesel
    {2,2,2000,35}, //2.0L Turbo Petrol +2000€
    {3,2,4000,35}  //3.5L V8 Petrol +4000€
};

int checkStock(Car car, bool isEng)
{

    int assemblingMargin = 10;
    int deliveryTime = 0;
    int finalPrice = car.price;

    // Matriz do stock
    // id 0, quantidade 1, preço 2, prazo 3

    if (colorStock[car.rims.id - 1][1] < 1)
    {
        if (colorStock[car.color.id - 1][3] > deliveryTime)
        {
            deliveryTime = colorStock[car.rims.id - 1][3];
        }
    };
    finalPrice = finalPrice + colorStock[car.color.id - 1][2];

    if (rimStock[car.rims.id - 1][1] < 1)
    {
        if (rimStock[car.rims.id - 1][3] > deliveryTime)
        {
            deliveryTime = rimStock[car.rims.id - 1][3];
        };
    };
    finalPrice = finalPrice + rimStock[car.rims.id - 1][2];

    if (windowStock[car.windows.id - 1][1] < 1)
    {
        if (windowStock[car.windows.id - 1][3] > deliveryTime)
        {
            deliveryTime = windowStock[car.windows.id - 1][3];
        };
    };
    finalPrice = finalPrice + windowStock[car.windows.id - 1][2];

    if (seatStock[car.seats.id - 1][1] < 1)
    {
        if (seatStock[car.seats.id - 1][3] > deliveryTime)
        {
            deliveryTime = seatStock[car.seats.id - 1][3];
        };
    };
    finalPrice = finalPrice + seatStock[car.seats.id - 1][2];

    if (radioStock[car.radio.id - 1][1] < 1)
    {
        if (radioStock[car.radio.id - 1][3] > deliveryTime)
        {
            deliveryTime = radioStock[car.radio.id - 1][3];
        };
    };
    finalPrice = finalPrice + radioStock[car.radio.id - 1][2];

    if (dashboardStock[car.dashboard.id - 1][1] < 1)
    {
        if (dashboardStock[car.dashboard.id - 1][3] > deliveryTime)
        {
            deliveryTime = dashboardStock[car.rims.id - 1][3];
        };
    };

    finalPrice = finalPrice + dashboardStock[car.dashboard.id - 1][2];
    
    if (kitStock[car.kit.id - 1][1] < 1)
    {
        if (kitStock[car.kit.id - 1][3] > deliveryTime)
        {
            deliveryTime = kitStock[car.kit.id - 1][3];
        };
    };

    finalPrice = finalPrice + kitStock[car.kit.id - 1][2];

    if (motorStock[car.motor.id - 1][1] < 1)
    {
        if (motorStock[car.motor.id - 1][3] > deliveryTime)
        {
            deliveryTime = motorStock[car.motor.id - 1][3];
        };
    };

    finalPrice = finalPrice + motorStock[car.motor.id - 1][2];

   
    currentSelection = 0;

    while (1)
    {
        system("cls");
        printf("--------------------------------------------------------\n");
        printf("                        %s                                  \n",isEng? "Order Summary":"Resumo do pedido");
         printf("--------------------------------------------------------\n");
        printf("%-14s %s\n",isEng ? "Model:":"Modelo:", car.model.option);
        printf("%-14s %s\n",isEng ? "Color:":"Cor:", car.color.option);
        printf("%-14s %s\n",isEng ? "Rims:":"Jantes:", car.rims.option);
        printf("%-14s %s\n",isEng ? "Windows:":"janelas:", car.windows.option);
        printf("%-14s %s\n",isEng ? "Bodykit:":"Kit:", car.kit.option);
        printf("%-14s %s\n",isEng ? "Seats:":"Bancos:", car.seats.option);
        printf("%-14s %s\n",isEng ? "Radio:":"Rádio:", car.radio.option);
        printf("%-14s %s\n",isEng ? "Dashboard:":"Mostrador:", car.dashboard.option);
        printf("%-14s %s\n",isEng ? "Motor:":"Motor:", car.motor.option);
        printf("-----------------------------------------------------------\n");
        printf("%-14s %d %s\n",isEng ? "Delivery time:":"Tempo para entrega:", deliveryTime + assemblingMargin, isEng ? "days":"dias");
        printf("%-14s %d€\n",isEng ? "Final price:":"Preço final:", finalPrice);
        printf("-----------------------------------------------------------\n");
        printf("%s %s\n", currentSelection == 0 ? ">" : " ", "Go back");
        printf("%s %s\n", currentSelection == 1 ? ">" : " ", "Confirm");
        int c = _getch();
        if (c == 224)
        {
            c = _getch();
            if (c == 72 && currentSelection > 0)
            {
                currentSelection--;
            };
            if (c == 80 && currentSelection < 1)
            {
                currentSelection++;
            };
        }
        else if (c == 13)
        {
            break;
        }
    }
    return currentSelection;
}

int menu(const char *title, Option options[], int quantOptions,bool isEng)
{

    while (1)
    {
        system("cls");
        printf("%s\n", title);
        for (int i = 0; i < quantOptions; i++)
        {
            printf("%s %s %d€ %s\n", i == currentSelection ? ">" : " ", options[i].option, options[i].price, !options[i].isAvailable ? isEng ?"(Not in stock)":"(Fora de stock)" : "");
        }

        int c = _getch();

        if (c == 224)
        {
            c = _getch();

            if (c == 72 && currentSelection > 0)
            {
                currentSelection--;
            }
            if (c == 80 && currentSelection < quantOptions - 1)
            {
                currentSelection++;
            }
        }

        else if (c == 13)
        {
            return currentSelection;
        }
    }
}



int main(void)
{

    Car newCar = {0};

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    bool isEng = true;

    int selectLanguage = menu("Welcome to APX, please select the language", langs, QUANT_LANGS,isEng);

    switch (selectLanguage)
    {
    case 0:
        isEng = false;
        break;
    case 1:
        isEng = true;
        break;
    case 2:
        return 0;

    default:
        break;
    }

    currentSelection = 0;
    system("cls");

    Option modelos[QUANT_MODELOS] = {
        {1, isEng ? "Classe A (starting at 80000€)" : "Classe A (80000€ base)", true},
        {2, isEng ? "In development" : "Em desenvolvimento", true}};

    Option exterior[QUANT_OPT_EXTERIOR] = {
        {1, isEng ? "Color" : "Cor", true},
        {2, isEng ? "Rims" : "Jantes", true,},
        {3, isEng ? "Windows" : "Janelas", true,},
        {4, isEng ? "Next" : "Próximo", true}};
    Option colors[QUANT_COLORS] = {
        {1, isEng ? "Black hawk" : "Falcão negro", colorStock[0][1] > 0, colorStock[0][2]},
        {2, isEng ? "Atlantic blue" : "Azul atlântico", colorStock[1][1] > 0,colorStock[1][2]},
        {3, isEng ? "Polar white" : "Branco polar", colorStock[2][1] > 0,colorStock[2][2]},
        {4, isEng ? "Apex green (Limited) +1000€" : "Verde predador (Limitada) +1000€", colorStock[3][1] > 0,colorStock[3][2]}};

    Option rims[QUANT_RIMS] = {
        {1, isEng ? "Default" : "Origem", rimStock[0][1] > 0},
        {2, isEng ? "Launch Edition (Limited) +700€" : "Edição de lançamento (Limitadas) +700€", rimStock[1][1] > 0},
        {3, isEng ? "Japan Racing +1000€" : "Japan Racing +1000€", rimStock[2][1] > 0}};
    Option windows[QUANT_WINDOWS] = {
        {1, isEng ? "Regular" : "Normais", windowStock[0][1] > 0},
        {2, isEng ? "Tinted +500€" : "Escurecidas +500€", windowStock[1][1] > 0}};

    Option interior[QUANT_OPT_INTERIOR] = {
        {1, isEng ? "Seats" : "Bancos", true},
        {2, isEng ? "Radio" : "Rádio", true},
        {3, isEng ? "Dashboard" : "Mostrador", true},
        {4, isEng ? "Next" : "Próximo", true}};

    Option seats[QUANT_SEATS] = {
        {1, isEng ? "Default" : "Originais", seatStock[0][1] > 0},
        {2, isEng ? "Leather seats +200€" : "Bancos de couro +200€", seatStock[1][1] > 0},
        {3, isEng ? "Alcantara Bucket seats +1000€" : "Bancos baquet de Alcantara +1000€", seatStock[2][1] > 0}};

    Option radio[QUANT_RADIO] = {
        {1, isEng ? "Default" : "Original", radioStock[0][1] > 0},
        {2, isEng ? "2DIN Radio +100€" : "2DIN Rádio +100€", radioStock[1][1] > 0},
        {3, isEng ? "Android Auto/CarPlay +300€" : "Android Auto/CarPlay +300€", radioStock[2][1] > 0}};

    Option dashboard[QUANT_DASHBOARD] = {
        {1, isEng ? "Default" : "Original", dashboardStock[0][1] > 0},
        {2, isEng ? "Sport +1000€" : "Desportivo +1000€", dashboardStock[1][1] > 0}};

    Option extras[QUANT_OPT_EXTRAS] = {
        {1, isEng ? "Bodykit" : "Kit de carroçaria",true},
        {2, isEng ? "Engine" : "Motor",true},
        {3, isEng ? "Next" : "Próximo",true}};

    Option kit[QUANT_KIT] = {
        {1, isEng ? "Default" : "Original", kitStock[0][1] > 1},
        {2, isEng ? "Sport Package +1000€" : "Pacote desportivo +1000€", kitStock[1][1]>1}};

    Option motor[QUANT_MOTOR] = {
        {1, isEng ? "Default 1.6L Diesel" : "1.6L Diesel",motorStock[0][1]>1},
        {2, isEng ? "2.0L Turbo Petrol +2000€" : "2.0L Turbo Gasolina +2000€",motorStock[1][1]>1},
        {3, isEng ? "3.5L V8 Petrol +4000€" : "3.5L V8 Gasolina +4000€",motorStock[2][1]>1}};

    if (isEng)
    {
        printf("Welcome to the configurator!\n");
        printf("Press any key to continue...\n");
    }
    else
    {
        printf("Bem vindo ao configurador\n");
        printf("Prime qualquer tecla para continuar...\n");
    }

     _getch();


    // inicio do configurador
    while(1){

    //seletor do modelo
    while (1)
    {
        system("cls");
        int selectModel = menu(isEng ? "Select the model" : "Seleciona o modelo", modelos, QUANT_MODELOS,isEng);
        if (currentSelection == 1)
        {
            system("cls");
            printf(isEng ? "Stay tuned for updates soon\n" : "Fica atento para novidades em breve\n");
            printf(isEng ? "Press any key to go back\n" : "Prime qualquer tecla para voltar atrás\n");
            int c = _getch();
        }
        else
        {
            newCar.model = modelos[currentSelection];
            newCar.price = 80000;
            currentSelection = 0;
            system("cls");
            break;
        }
    }

    // configuraçao do exterior
    while (1)
    {
        // seletores do exterior
        while (1)
        {
            system("cls");
            int selectExteriorOption = menu(isEng ? "Okay let's start with the exterior" : "Okay vamos começar pelo exterior", exterior, QUANT_OPT_EXTERIOR,isEng);
            system("cls");
            switch (currentSelection)
            {
            case 0:
                int selectColor = menu(isEng ? "Color Selection" : "Escolha da cor", colors, QUANT_COLORS,isEng);
                newCar.color = colors[currentSelection];
                currentSelection = 0;
                break;
            case 1:
                currentSelection = 0;
                int selectRim = menu(isEng ? "Rim Selection" : "Escolha as jantes", rims, QUANT_RIMS,isEng);
                newCar.rims = rims[currentSelection];
                currentSelection = 1;
                break;
            case 2:
                currentSelection = 0;
                int selectWindows = menu(isEng ? "Window Selection" : "Escolha as janelas", windows, QUANT_WINDOWS,isEng);
                newCar.windows = windows[currentSelection];
                currentSelection = 2;
                break;

            case 3:
                break;

            default:
                break;
            }

            if (currentSelection == 3)
            {

                if (newCar.color.id == 0 || newCar.rims.id == 0 || newCar.windows.id == 0)
                {
                    printf("%s\n", isEng ? "Please complete the configuration before proceeding" : "Por favor complete a configuração antes de prosseguir");
                    _getch();
                }
                else
                {
                    break;
                }
            }
        }

        currentSelection = 0;

        while (1)
        {
            system("cls");

            printf("%s %s\n", isEng ? "Model:" : "Modelo:", newCar.model.option);
            printf("%s %s\n", isEng ? "Color:" : "Cor:", newCar.color.option);
            printf("%s %s\n", isEng ? "Rims:" : "Jantes:", newCar.rims.option);
            printf("%s %s\n", isEng ? "Windows:" : "Janelas:", newCar.windows.option);

            printf("%s %s\n", currentSelection == 0 ? ">" : " ", isEng ? "Go Back" : "Voltar atrás");
            printf("%s %s\n", currentSelection == 1 ? ">" : " ", isEng ? "Continue" : "Continuar");

            int c = _getch();
            if (c == 224)
            {
                c = _getch();
                if (c == 80 && currentSelection < 1)
                {
                    currentSelection++;
                }
                if (c == 72 && currentSelection > 0)
                {
                    currentSelection--;
                }
            }
            else if (c == 13)
            {
                break;
            }
        }
        if (currentSelection == 1)
        {
            break;
        }
    }

    currentSelection = 0;

    // Configurador interior
    while (1)
    {
        //seletores do interior
        while (1)
        {
            system("cls");
            int selectInteriorOption = menu(isEng ? "Now let's move on to the interior" : "Agora vamos passar para o interior", interior, QUANT_OPT_INTERIOR,isEng);
            system("cls");
            switch (currentSelection)
            {
            case 0:
                int selectSeats = menu(isEng ? "Seat Selection" : "Escolha os bancos", seats, QUANT_SEATS,isEng);
                newCar.seats = seats[currentSelection];
                currentSelection = 0;
                break;
            case 1:
                currentSelection = 0;
                int selectRadio = menu(isEng ? "Radio Selection" : "Escolha o rádio", radio, QUANT_RADIO,isEng);
                newCar.radio = radio[currentSelection];
                currentSelection = 1;
                break;
            case 2:
                currentSelection = 0;
                int selectDashboard = menu(isEng ? "Dashboard Selection" : "Escolha o mostrador", dashboard, QUANT_DASHBOARD,isEng);
                newCar.dashboard = dashboard[currentSelection];
                currentSelection = 2;
                break;

            case 3:
                break;
            }

            if (currentSelection == 3)
            {
                if (newCar.seats.id == 0 || newCar.radio.id == 0 || newCar.dashboard.id == 0)
                {
                    printf("%s\n", isEng ? "Please complete the configuration before proceeding" : "Por favor complete a configuração antes de prosseguir");
                    _getch();
                }
                else
                {
                    break;
                }
            }
        }

        currentSelection = 0;
        while (1)
        {
            system("cls");
            printf("%s %s\n", isEng ? "Seats:" : "Bancos:", newCar.seats.option);
            printf("%s %s\n", isEng ? "Radio:" : "Rádio:", newCar.radio.option);
            printf("%s %s\n", isEng ? "Dashboard:" : "Mostrador:", newCar.dashboard.option);

            printf("%s %s\n", currentSelection == 0 ? ">" : " ", isEng ? "Go Back" : "Voltar atrás");
            printf("%s %s\n", currentSelection == 1 ? ">" : " ", isEng ? "Continue" : "Continuar");

            int c = _getch();
            if (c == 224)
            {
                c = _getch();
                if (c == 80 && currentSelection < 1)
                {
                    currentSelection++;
                }
                if (c == 72 && currentSelection > 0)
                {
                    currentSelection--;
                }
            }
            else if (c == 13)
            {
                break;
            }
        }

        if (currentSelection == 1)
        {
            break;
        }
    }

    system("cls");

    
//configuracao extras
while(1){
currentSelection = 0;
    //seletores extras 
    while(1){
        int selectExtras = menu(isEng ? "let's move on to the extras":"Vamos avançar para os extras",extras,QUANT_OPT_EXTRAS,isEng);

        switch (selectExtras)
        {
        case 0:
            currentSelection = 0;
            int selectBodykit = menu(isEng ? "Choose a BodyKit":"Escolhe um BodyKit",kit,QUANT_KIT,isEng);
            newCar.kit = kit[selectBodykit];
            currentSelection = 0;
            break;
        case 1:
        currentSelection = 0;
            int selectMotor = menu(isEng ? "Choose a motor":"Escolhe um motor",motor,QUANT_MOTOR,isEng);
            newCar.motor = motor[selectMotor];
            currentSelection = 1;
            break;
        case 2:
        currentSelection = 2;
            break;
    }

    if(currentSelection == 2){
        if(newCar.motor.id == 0 || newCar.kit.id == 0){
                system("cls");
                printf(isEng ? "Please complete the configuration before moving forward":"Por favor complete a configuração antes de continuar");
            _getch();
        }else{
            break;
        }
    }
}
        currentSelection = 0;
        while (1)
        {
            system("cls");
            printf("%s %s\n", isEng ? "BodyKit:" : "Bodykit:", newCar.kit.option);
            printf("%s %s\n", isEng ? "Motor:" : "Motor:", newCar.motor.option);

            printf("%s %s\n", currentSelection == 0 ? ">" : " ", isEng ? "Go Back" : "Voltar atrás");
            printf("%s %s\n", currentSelection == 1 ? ">" : " ", isEng ? "Continue" : "Continuar");

            int c = _getch();
            if (c == 224)
            {
                c = _getch();
                if (c == 80 && currentSelection < 1)
                {
                    currentSelection++;
                }
                if (c == 72 && currentSelection > 0)
                {
                    currentSelection--;
                }
            }
            else if (c == 13)
            {
                break;
            }
        }

        if(currentSelection == 1){
            break;
        }
    
}

    int confirmation = checkStock(newCar,isEng);
    if (confirmation == 1){
        break;
    } 
}

    return 0;
}