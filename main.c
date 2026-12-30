#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <stdbool.h>
#include <string.h>

// variaveis de quantidades globais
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
#define QUANT_PAYMENT_OPT 3
#define QUANT_ALL_OPTS 8

// estrutura das opçoes
typedef struct
{
    int id;
    const char *option;
} Option;

// estrutura das partes do carro, herda struct opcao
typedef struct
{
    Option option;
    int *stock;
    int price;
} CarPartOption;

// Estrutura do carro, herda struct CarPartOption
typedef struct
{
    int id;
    char owner[50];
    CarPartOption model;
    CarPartOption color;
    CarPartOption rims;
    CarPartOption windows;
    CarPartOption seats;
    CarPartOption radio;
    CarPartOption dashboard;
    CarPartOption kit;
    CarPartOption motor;
    int price;
    Option paymentMethod;
    int deliveryTime;
    double IVA;
    double priceAfterIVA;

} Car;

Option langs[QUANT_LANGS] = {{1, "Português"}, {2, "English"}, {3, "Quit/Sair"}};

// struct carro inicializado vazio
Car orders[10] = {0};

int currentSelection = 0;

// matrizes de stock
//  id, quantidade, preço, prazo

// stock de modelos
int modelStock[2][4] = {
    {1, 1, 80000, 10}, // Classe A
    {2, 1, 0, 10}      //  em desenvolvimento
};

// stock de cores
int colorStock[4][4] = {
    {1, 0, 0, 10},   // Black hawk
    {2, 1, 0, 10},   // Atlantic blue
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
    {2, 2, 100, 25}, // 2DIN Radio
    {3, 2, 300, 25}  // Android Auto/CarPlay
};

// stock de dashboards
int dashboardStock[2][4] = {
    {1, 2, 0, 25},   // Default
    {2, 2, 1000, 25} // Sport
};

int kitStock[2][4] = {
    {1, 2, 0, 35},   // Default
    {2, 2, 1000, 35} // Sport Package +1000€
};

int motorStock[3][4] = {
    {1, 2, 0, 35},    // Default 1.6L Diesel
    {2, 2, 2000, 35}, // 2.0L Turbo Petrol +2000€
    {3, 2, 4000, 35}  // 3.5L V8 Petrol +4000€
};

//deteta á, à, â, ã, ç, é, ê, í, ó, ô, õ, ú, ü

int sepecialCars(const char *word){
    int count = 0;
    
      
    if(strstr(word,"á") != NULL){
        count++;
       }
        if(strstr(word,"à") != NULL){
        count++;
       }
        if(strstr(word,"â") != NULL){
        count++;
       }
       if(strstr(word,"ã") != NULL){
        count++;
       }
       if(strstr(word,"é") != NULL){
        count++;
       }
       if(strstr(word,"ê") != NULL){
        count++;
       }
       if(strstr(word,"í") != NULL){
        count++;
       }
       if(strstr(word,"ó") != NULL){
        count++;
       }
       if(strstr(word,"ô") != NULL){
        count++;
       }
       if(strstr(word,"õ") != NULL){
        count++;
       }
       if(strstr(word,"ú") != NULL){
        count++;
       }
       if(strstr(word,"ç") != NULL){
        count++;
       }

    return count;
}

void stage(bool isEng, int stage){
    if(isEng){
        printf("%s ---- %s ---- %s ---- %s ---- %s\n",stage == 1 ? "[Exterior]":"Exterior",stage == 2 ? "[Interior]":"Interior",stage == 3 ? "[Extras]":"Extras",stage == 4 ? "[Confirmation]":"Confirmation", stage == 5 ? "[Payment]":"Payment");
    }else{
        printf("%s ---- %s ---- %s ---- %s ---- %s\n",stage == 1 ? "[Exterior]":"Exterior",stage == 2 ? "[Interior]":"Interior",stage == 3 ? "[Extras]":"Extras",stage == 4 ? "[Confirmação]":"Confirmação",stage == 5 ? "[Pagamento]":"Pagamento");    }

}

// funçao para criar menus, com titulo e opcoes dinamicas
int menu(const char *title,Option options[], int quantOptions,bool isEng, int currentStage)
{
    while (1)
    {
        system("cls");
        stage(isEng,currentStage);
        printf("\n");
        printf("%s\n",title);
        printf("-------------------------------------------------------------\n");
        for (int i = 0; i < quantOptions; i++)
        {
            printf("%s %s\n", i == currentSelection ? ">" : " ", options[i].option);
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

// funçao para criar o pedido, manda para o vetor de pedidos e retira material do stock
void order(Car *car, bool isEng)
{

    Option paymentOptions[QUANT_PAYMENT_OPT] = {
        {1, isEng ? "Bank transfer" : "Transferencia bancária"},
        {2, isEng ? "Cash" : "Numerário"},
        {3, isEng ? "Credit" : "Crédito"}};

    if (colorStock[car->color.option.id - 1][1] > 0)
    {
        colorStock[car->color.option.id - 1][1]--;
    };
    if (rimStock[car->rims.option.id - 1][1] > 0)
    {
        rimStock[car->rims.option.id - 1][1]--;
    };

    if (windowStock[car->windows.option.id - 1][1] > 0)
    {
        windowStock[car->windows.option.id - 1][1]--;
    };
    if (seatStock[car->seats.option.id - 1][1] > 0)
    {
        seatStock[car->seats.option.id - 1][1]--;
    };
    if (radioStock[car->radio.option.id - 1][1] > 0)
    {
        radioStock[car->radio.option.id - 1][1]--;
    };
    if (dashboardStock[car->dashboard.option.id - 1][1] > 0)
    {
        dashboardStock[car->dashboard.option.id - 1][1]--;
    };
    if (kitStock[car->kit.option.id - 1][1] > 0)
    {
        kitStock[car->kit.option.id - 1][1]--;
    };
    if (motorStock[car->motor.option.id - 1][1] > 0)
    {
        motorStock[car->motor.option.id - 1][1]--;
    };

    printf("%s\n", isEng ? "Please input the client's name" : "Insira o nome do cliente");
    scanf("%49[^\n]", car->owner);

    system("cls");
    currentSelection = 0;
    int paymentMethod = menu(isEng? "Payment method":"Método de pagamento",paymentOptions, QUANT_PAYMENT_OPT,isEng,5);

    switch (paymentMethod)
    {
    case 0:
        car->paymentMethod = paymentOptions[0];
        break;
    case 1:
        car->paymentMethod = paymentOptions[1];
        break;
    case 2:
        car->paymentMethod = paymentOptions[2];
        break;
    default:
        break;
    }

    if (orders[9].id == 0)
    {
        for (int i = 0; i < 10; i++)
        {
            if (orders[i].id == 0)
            {
                car->id = i + 1;
                orders[i] = *car;
                break;
            }
        }
    }
    else
    {
        printf("%s", isEng ? "Currently at full capacity, this order will not be fullfilled" : "Capacidade máxima atingida, nao será possivel concluir esta encomenda");
        _getch();
    }
};

// funcao para mostrar um pedido especifico da lista de pedidos, aceita argumento do tipo car e da print
void orderSummary(Car car, bool isEng)
{
    printf("--------------------------------------------------------\n");
    printf("%s                                                      \n", isEng ? "Order Summary" : "Resumo do pedido");
    printf("--------------------------------------------------------\n");
    printf("%-10s %-*s %5d€\n", isEng ? "Model:" : "Modelo:",35 + sepecialCars(car.model.option.option), car.model.option.option, car.model.price);
    printf("%-10s %-*s %5d€\n", isEng ? "Color:" : "Cor:",35 + sepecialCars(car.color.option.option), car.color.option.option, car.color.price);
    printf("%-10s %-*s %5d€\n", isEng ? "Rims:" : "Jantes:",35 + sepecialCars(car.rims.option.option), car.rims.option.option, car.rims.price);
    printf("%-10s %-*s %5d€\n", isEng ? "Windows:" : "janelas:",35 + sepecialCars(car.windows.option.option), car.windows.option.option, car.windows.price);
    printf("%-10s %-*s %5d€\n", isEng ? "Bodykit:" : "Kit:",35 + sepecialCars(car.kit.option.option), car.kit.option.option, car.kit.price);
    printf("%-10s %-*s %5d€\n", isEng ? "Seats:" : "Bancos:",35 + sepecialCars(car.seats.option.option), car.seats.option.option, car.seats.price);
    printf("%-10s %-*s %5d€\n", isEng ? "Radio:" : "Radio:",35 + sepecialCars(car.radio.option.option), car.radio.option.option, car.radio.price);
    printf("%-10s %-*s %5d€\n", isEng ? "Dashboard:" : "Mostrador:",35 + sepecialCars(car.dashboard.option.option), car.dashboard.option.option, car.dashboard.price);
    printf("%-10s %-*s %5d€\n", isEng ? "Motor:" : "Motor:",35 + sepecialCars(car.motor.option.option), car.motor.option.option, car.motor.price);
    printf("--------------------------------------------------------\n");
    printf("%-41s %10.2f€\n", isEng ? "Subtotal:" : "Subtotal:", (double)car.price);
    printf("%-41s %10.2f€\n", isEng ? "Taxes:" : "Imposto:", car.IVA);
    printf("%-41s %10.2f€\n", isEng ? "Total:" : "Total:", car.priceAfterIVA);
    printf("--------------------------------------------------------\n");
    printf("%-27s %25s\n", isEng ? "Name:" : "Nome:", car.owner);
    printf("%-27s %25s\n", isEng ? "Payment method:" : "Método de pagamento:", car.paymentMethod.option);
}

// funçao para ir verificar o stock apos setup completo e mostrar o sumario do setup
int checkStock(Car *car, bool isEng,int currentStage)
{

    int assemblingMargin = 10;
    int deliveryTime = 0;
    int finalPrice = car->model.price;

    // Matriz do stock
    // id 0, quantidade 1, preço 2, prazo 3
    if (colorStock[car->color.option.id - 1][1] < 1)
    {
        if (colorStock[car->color.option.id - 1][3] > deliveryTime)
        {
            deliveryTime = colorStock[car->color.option.id - 1][3];
        }
    };
    finalPrice = finalPrice + colorStock[car->color.option.id - 1][2];

    if (rimStock[car->rims.option.id - 1][1] < 1)
    {
        if (rimStock[car->rims.option.id - 1][3] > deliveryTime)
        {
            deliveryTime = rimStock[car->rims.option.id - 1][3];
        };
    };
    finalPrice = finalPrice + rimStock[car->rims.option.id - 1][2];

    if (windowStock[car->windows.option.id - 1][1] < 1)
    {
        if (windowStock[car->windows.option.id - 1][3] > deliveryTime)
        {
            deliveryTime = windowStock[car->windows.option.id - 1][3];
        };
    };
    finalPrice = finalPrice + windowStock[car->windows.option.id - 1][2];

    if (seatStock[car->seats.option.id - 1][1] < 1)
    {
        if (seatStock[car->seats.option.id - 1][3] > deliveryTime)
        {
            deliveryTime = seatStock[car->seats.option.id - 1][3];
        };
    };
    finalPrice = finalPrice + seatStock[car->seats.option.id - 1][2];

    if (radioStock[car->radio.option.id - 1][1] < 1)
    {
        if (radioStock[car->radio.option.id - 1][3] > deliveryTime)
        {
            deliveryTime = radioStock[car->radio.option.id - 1][3];
        };
    };
    finalPrice = finalPrice + radioStock[car->radio.option.id - 1][2];

    if (dashboardStock[car->dashboard.option.id - 1][1] < 1)
    {
        if (dashboardStock[car->dashboard.option.id - 1][3] > deliveryTime)
        {
            deliveryTime = dashboardStock[car->dashboard.option.id - 1][3];
        };
    };

    finalPrice = finalPrice + dashboardStock[car->dashboard.option.id - 1][2];

    if (kitStock[car->kit.option.id - 1][1] < 1)
    {
        if (kitStock[car->kit.option.id - 1][3] > deliveryTime)
        {
            deliveryTime = kitStock[car->kit.option.id - 1][3];
        };
    };

    finalPrice = finalPrice + kitStock[car->kit.option.id - 1][2];

    if (motorStock[car->motor.option.id - 1][1] < 1)
    {
        if (motorStock[car->motor.option.id - 1][3] > deliveryTime)
        {
            deliveryTime = motorStock[car->motor.option.id - 1][3];
        };
    };

    finalPrice = finalPrice + motorStock[car->motor.option.id - 1][2];


    car->deliveryTime = deliveryTime + assemblingMargin;
    car->price = finalPrice;
    car->IVA = finalPrice*0.23;
    car->priceAfterIVA = car->price + car->IVA;

    currentSelection = 0;

    while (1)
    {
        system("cls");
        stage(isEng,currentStage);
        printf("--------------------------------------------------------\n");
        printf("%s                                                      \n", isEng ? "Order Summary" : "Resumo do pedido");
        printf("--------------------------------------------------------\n");
        printf("%-10s %-*s %5d€\n", isEng ? "Model:" : "Modelo:",35 + sepecialCars(car->model.option.option), car->model.option.option, car->model.price);
        printf("%-10s %-*s %5d€ | %d\n", isEng ? "Color:" : "Cor:",35 + sepecialCars(car->color.option.option), car->color.option.option, car->color.price, colorStock[car->color.option.id - 1][1] < 1 ? colorStock[car->color.option.id - 1][3] : 0);
        printf("%-10s %-*s %5d€ | %d\n", isEng ? "Rims:" : "Jantes:",35 + sepecialCars(car->rims.option.option), car->rims.option.option, car->rims.price, rimStock[car->rims.option.id - 1][1] < 1 ? rimStock[car->rims.option.id - 1][3] : 0);
        printf("%-10s %-*s %5d€ | %d\n", isEng ? "Windows:" : "janelas:",35 + sepecialCars(car->windows.option.option), car->windows.option.option, car->windows.price, windowStock[car->windows.option.id - 1][1] < 1 ? windowStock[car->windows.option.id - 1][3] : 0);
        printf("%-10s %-*s %5d€ | %d\n", isEng ? "Bodykit:" : "Kit:",35 + sepecialCars(car->kit.option.option), car->kit.option.option, car->kit.price, kitStock[car->kit.option.id - 1][1] < 1 ? kitStock[car->kit.option.id - 1][3] : 0);
        printf("%-10s %-*s %5d€ | %d\n", isEng ? "Seats:" : "Bancos:",35 + sepecialCars(car->seats.option.option), car->seats.option.option, car->seats.price, seatStock[car->seats.option.id - 1][1] < 1 ? seatStock[car->seats.option.id - 1][3] : 0);
        printf("%-10s %-*s %5d€ | %d\n", isEng ? "Radio:" : "Radio:",35 + sepecialCars(car->radio.option.option), car->radio.option.option, car->radio.price, radioStock[car->radio.option.id - 1][1] < 1 ? radioStock[car->radio.option.id - 1][3] : 0);
        printf("%-10s %-*s %5d€ | %d\n", isEng ? "Dashboard:" : "Mostrador:",35 + sepecialCars(car->dashboard.option.option), car->dashboard.option.option, car->dashboard.price, dashboardStock[car->dashboard.option.id - 1][1] < 1 ? dashboardStock[car->dashboard.option.id - 1][3] : 0);
        printf("%-10s %-*s %5d€ | %d\n", isEng ? "Motor:" : "Motor:",35 + sepecialCars(car->motor.option.option), car->motor.option.option, car->motor.price, motorStock[car->motor.option.id - 1][1] < 1 ? motorStock[car->motor.option.id - 1][3] : 0);
        printf("--------------------------------------------------------\n");
        printf("%-41s %10.2f€\n", isEng ? "Subtotal:" : "Subtotal:", (double)finalPrice);
        printf("%-41s %10.2f€\n", isEng ? "Taxes:" : "Imposto:", car->IVA);
        printf("%-41s %10.2f€\n", isEng ? "Total:" : "Total:", car->priceAfterIVA);
        printf("%-42s %10d\n", isEng ? "Delivery time (days):" : "Tempo para entrega (dias):", car->deliveryTime);
        printf("--------------------------------------------------------\n");
        printf("%s %s                                                   \n", currentSelection == 0 ? ">" : " ", isEng ? "Switch parts":"Alterar");
        printf("%s %s                                                   \n", currentSelection == 1 ? ">" : " ", isEng ? "Confirm":"Confirmar");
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

// funcao para criar menus especificamente para partes do veiculo, inclui verificaçao ao stock para mostrar se esta disponivel ou nao e preço
int partSelector(const char *title, CarPartOption options[], int quantOptions, bool isEng,int currentStage)
{
    while (1)
    {
        system("cls");
        stage(isEng,currentStage);
        printf("\n");
        printf("%s\n",title);
        printf("-------------------------------------------------------------\n");
        for (int i = 0; i < quantOptions; i++)
        {
            printf("%s %-*s %d€ %s\n", i == currentSelection ? ">" : " ", 35 + sepecialCars(options[i].option.option) ,options[i].option.option ,options[i].price, *options[i].stock < 1 ? isEng ? "(Not in stock)" : "(Fora de stock)" : "");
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
    // premitir usar caracteres especiais tipo "ç"
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    bool isEng = true;

    // seletor da linguagem
    while (1)
    {
        system("cls");
        printf("Escolha a linguagem / Select the language\n");
        printf("---------------------------------------------\n");
        for (int i = 0; i < QUANT_LANGS; i++)
        {
            printf("%s %s\n", i == currentSelection ? ">" : " ", langs[i].option);
        }

        int c = _getch();

        if (c == 224)
        {
            c = _getch();

            if (c == 72 && currentSelection > 0)
            {
                currentSelection--;
            }
            if (c == 80 && currentSelection < QUANT_LANGS - 1)
            {
                currentSelection++;
            }
        }

        else if (c == 13)
        {
            break;;
        }
    }

    switch (currentSelection)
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

    // vetores de opcoes distinguidos entre type Option quando é opcao e type CarPartOption quando é uma parte do veiculo,
    //  contem a informaçao de quantidade existente em stock verificada diretamente no stock assim como o preço
    // nao está no inicio do programa porque precisavamos da variavel da lingua para saber qual lingua usar

    Option allOptions[8] = {
        {1, isEng ? "Color" : "Cor"},
        {2, isEng ? "Rims" : "Jantes"},
        {3, isEng ? "Windows" : "Janelas"},
        {4, isEng ? "Seats" : "Bancos"},
        {5, isEng ? "Radio" : "Rádio"},
        {6, isEng ? "Dashboard" : "Mostrador"},
        {7, isEng ? "Bodykit" : "Kit de carroçaria"},
        {8, isEng ? "Engine" : "Motor"}};

    Option exterior[QUANT_OPT_EXTERIOR] = {
        {1, isEng ? "Color" : "Cor"},
        {2, isEng ? "Rims" : "Jantes"},
        {3, isEng ? "Windows" : "Janelas"},
        {4, isEng ? "Next" : "Próximo"}};

    Option interior[QUANT_OPT_INTERIOR] = {
        {1, isEng ? "Seats" : "Bancos"},
        {2, isEng ? "Radio" : "Rádio"},
        {3, isEng ? "Dashboard" : "Mostrador"},
        {4, isEng ? "Next" : "Próximo"}};

    Option extras[QUANT_OPT_EXTRAS] = {
        {1, isEng ? "Bodykit" : "Kit de carroçaria"},
        {2, isEng ? "Engine" : "Motor"},
        {3, isEng ? "Next" : "Próximo"}};

    CarPartOption modelos[QUANT_MODELOS] = {
        {{1, isEng ? "Classe A" : "Classe A"}, &modelStock[0][1], modelStock[0][2]},
        {{2, isEng ? "In development" : "Em desenvolvimento"}, &modelStock[1][1], modelStock[1][2]}};

    CarPartOption colors[QUANT_COLORS] = {
        {{1, isEng ? "Black hawk" : "Falcão negro"}, &colorStock[0][1], colorStock[0][2]},
        {{2, isEng ? "Atlantic blue" : "Azul atlântico"}, &colorStock[1][1], colorStock[1][2]},
        {{3, isEng ? "Polar white" : "Branco polar"}, &colorStock[2][1], colorStock[2][2]},
        {{4, isEng ? "Apex green (Limited)" : "Verde predador (Limitada)"}, &colorStock[3][1], colorStock[3][2]}};

    CarPartOption rims[QUANT_RIMS] = {
        {{1, isEng ? "Default" : "Origem"}, &rimStock[0][1], rimStock[0][2]},
        {{2, isEng ? "Launch Edition (Limited)" : "Especiais de lançamento (Limitadas)"}, &rimStock[1][1], rimStock[1][2]},
        {{3, isEng ? "Japan Racing" : "Japan Racing"}, &rimStock[2][1], rimStock[2][2]}};
    CarPartOption windows[QUANT_WINDOWS] = {
        {{1, isEng ? "Regular" : "Normais"}, &windowStock[0][1], windowStock[0][2]},
        {{2, isEng ? "Tinted" : "Escurecidas"}, &windowStock[1][1], windowStock[1][2]}};

    CarPartOption seats[QUANT_SEATS] = {
        {{1, isEng ? "Default" : "Originais"}, &seatStock[0][1], seatStock[0][2]},
        {{2, isEng ? "Leather seats" : "Bancos de couro"}, &seatStock[1][1], seatStock[1][2]},
        {{3, isEng ? "Alcantara Bucket seats" : "Bancos baquet de Alcântara"}, &seatStock[2][1], seatStock[2][2]}};

    CarPartOption radio[QUANT_RADIO] = {
        {{1, isEng ? "Default" : "Original"}, &radioStock[0][1], radioStock[0][2]},
        {{2, isEng ? "2DIN Radio" : "2DIN Rádio"}, &radioStock[1][1], radioStock[1][2]},
        {{3, isEng ? "Android Auto/CarPlay" : "Android Auto/CarPlay"}, &radioStock[2][1], radioStock[2][2]}};

    CarPartOption dashboard[QUANT_DASHBOARD] = {
        {{1, isEng ? "Default" : "Original"}, &dashboardStock[0][1], dashboardStock[0][2]},
        {{2, isEng ? "Sport" : "Desportivo"}, &dashboardStock[1][1], dashboardStock[1][2]}};

    CarPartOption kit[QUANT_KIT] = {
        {{1, isEng ? "Default" : "Original"}, &kitStock[0][1], kitStock[0][2]},
        {{2, isEng ? "Sport Package" : "Pacote desportivo"}, &kitStock[1][1], kitStock[1][2]}};

    CarPartOption motor[QUANT_MOTOR] = {
        {{1, isEng ? "Default 1.6L Diesel" : "1.6L Diesel"}, &motorStock[0][1], motorStock[0][2]},
        {{2, isEng ? "2.0L Turbo Petrol" : "2.0L Turbo Gasolina"}, &motorStock[1][1], motorStock[1][2]},
        {{3, isEng ? "3.5L V8 Petrol" : "3.5L V8 Gasolina"}, &motorStock[2][1], motorStock[2][2]}};

    // inicio do configurador
    while (1)
    {
        system("cls");
        if (orders[9].id != 0)
        {
            printf("%s\n", isEng ? "Currently at full capacity, no more orders can be fullfilled" : "Capacidade máxima atingida, não vai ser possivel completar mais encomendas");
            _getch();
        }
        // carro inicializado com todos os valor a 0
        Car newCar = {0};
        // menu inicial
        while (1)
        {
            system("cls");
            currentSelection = 0;
            while (1)
            {
                system("cls");
                printf("%s %s\n", currentSelection == 0 ? ">" : " ", isEng ? "New configuration" : "Nova configuração");
                printf("%s %s\n", currentSelection == 1 ? ">" : " ", isEng ? "Active Orders" : "Pedidos ativos");
                printf("%s %s\n", currentSelection == 2 ? ">" : " ", isEng ? "Quit" : "Sair");

                int c = _getch();
                if (c == 224)
                {
                    c = _getch();
                    if (c == 72 && currentSelection > 0)
                    {
                        currentSelection--;
                    };
                    if (c == 80 && currentSelection < 2)
                    {
                        currentSelection++;
                    };
                }
                else if (c == 13)
                {
                    break;
                }
            }
            if (currentSelection == 1)
            {

                // pagina de pedidos
                currentSelection = 0;
                while (1)
                {
                    system("cls");
                    printf("%s\n", isEng ? "Active orders" : "Encomendas atuais");
                    for (int i = 0; i < 10; i++)
                    {
                        printf("----------------------------------\n");
                        printf("%s %d %s\n", currentSelection == i ? ">" : " ", orders[i].id, orders[i].owner);
                    }
                    printf("----------------------------------\n");
                    printf("%s %s\n", currentSelection == 10 ? ">" : " ", isEng ? "Go back" : "Voltar atrás");
                    int c = _getch();
                    if (c == 224)
                    {
                        c = _getch();

                        if (c == 72 && currentSelection > 0)
                        {
                            currentSelection--;
                        }
                        if (c == 80 && currentSelection < 10)
                        {
                            currentSelection++;
                        }
                    }
                    else if (c == 13)
                    {
                        break;
                    }
                }

                if (currentSelection == 10)
                {
                    continue;
                }
                else
                {
                    if (orders[currentSelection].id != 0)
                    {
                        system("cls");
                        orderSummary(orders[currentSelection], isEng);
                        _getch();
                    }
                }
            }
            else if (currentSelection == 2)
            {
                return 0;
            }
            else
            {
                break;
            }
        }

        // inicio da configuraçao
        while (1)
        {
            system("cls");

            currentSelection = partSelector(isEng ? "Model" : "Modelo", modelos, QUANT_MODELOS, isEng,0);
            if (currentSelection == 1)
            {
                system("cls");
                printf(isEng ? "Stay tuned for updates soon\n" : "Fica atento para novidades em breve\n");
                printf(isEng ? "Press any key to go back\n" : "Prime qualquer tecla para voltar atrás\n");
                _getch();
            }
            else
            {
                newCar.model = modelos[currentSelection];
                newCar.price = modelos[currentSelection].price;
                currentSelection = 0;
                system("cls");
                break;
            }
        }

        // configuraçao do exterior, checkpoint do exterior
        while (1)
        {
            // seletores do exterior
            while (1)
            {
                system("cls");
                int selectExterior = menu(isEng ? "Exterior":"Exterior",exterior, QUANT_OPT_EXTERIOR,isEng,1);
                system("cls");
                switch (selectExterior)
                {
                case 0:
                    currentSelection = partSelector(isEng ? "Color" : "Cor", colors, QUANT_COLORS, isEng,1);
                    newCar.color = colors[currentSelection];
                    currentSelection = 0;
                    break;
                case 1:
                    currentSelection = 0;
                    currentSelection = partSelector(isEng ? "Rims" : "Jantes", rims, QUANT_RIMS, isEng,1);
                    newCar.rims = rims[currentSelection];
                    currentSelection = 1;
                    break;
                case 2:
                    currentSelection = 0;
                    currentSelection = partSelector(isEng ? "Windows" : "Janelas", windows, QUANT_WINDOWS, isEng,1);
                    newCar.windows = windows[currentSelection];
                    currentSelection = 2;
                    break;

                case 3:
                    break;

                default:
                    break;
                }

                if (selectExterior == 3)
                {
                    // verificar que todas as partes foram escolhidas antes de avançar
                    if (newCar.color.option.id == 0 || newCar.rims.option.id == 0 || newCar.windows.option.id == 0)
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

            // sumario das escolhas do exterior, permite voltar atras
            while (1)
            {
                
                system("cls");
                stage(isEng,1);
                printf("\n");
                printf("%s\n", isEng ? "Exterior" : "Exterior");
                printf("-------------------------------------------------------------\n");
                printf("%-15s %-*s %5d€\n", isEng ? "Color:" : "Cor:",35 + sepecialCars(newCar.color.option.option), newCar.color.option.option, newCar.color.price);
                printf("%-15s %-*s %5d€\n", isEng ? "Rims:" : "Jantes:",35 + sepecialCars(newCar.rims.option.option), newCar.rims.option.option, newCar.rims.price);
                printf("%-15s %-*s %5d€\n", isEng ? "Windows:" : "Janelas:",35 + sepecialCars(newCar.windows.option.option), newCar.windows.option.option, newCar.windows.price);
                printf("-------------------------------------------------------------\n");
                printf("%s %s                                                        \n", currentSelection == 0 ? ">" : " ", isEng ? "Go Back" : "Voltar atrás");
                printf("%s %s                                                        \n", currentSelection == 1 ? ">" : " ", isEng ? "Continue" : "Continuar");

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

        // Configurador interior, checkpoint
        while (1)
        {
            // seletores do interior
            while (1)
            {
                system("cls");
                int selectInterior = menu(isEng ? "Interior":"Interior",interior, QUANT_OPT_INTERIOR,isEng,2);
                system("cls");
                switch (selectInterior)
                {
                case 0:
                    currentSelection = partSelector(isEng ? "Seats" : "Bancos", seats, QUANT_SEATS, isEng,2);
                    newCar.seats = seats[currentSelection];
                    currentSelection = 0;
                    break;
                case 1:
                    currentSelection = 0;
                    currentSelection = partSelector(isEng ? "Radio" : "Rádio", radio, QUANT_RADIO, isEng,2);
                    newCar.radio = radio[currentSelection];
                    currentSelection = 1;
                    break;
                case 2:
                    currentSelection = 0;
                    currentSelection = partSelector(isEng ? "Dashboard" : "Mostrador", dashboard, QUANT_DASHBOARD, isEng,2);
                    newCar.dashboard = dashboard[currentSelection];
                    currentSelection = 2;
                    break;

                case 3:
                    break;
                }

                if (selectInterior == 3)
                {
                    // verificar se esta completo antes de avançar
                    if (newCar.seats.option.id == 0 || newCar.radio.option.id == 0 || newCar.dashboard.option.id == 0)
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
            // resumo das escolhas do interior, permite voltar ao inicio da seccao
            while (1)
            {
                
                system("cls");
                stage(isEng,2);
                printf("\n");
                printf("%s\n", isEng ? "Interior" : "Interior");
                printf("-------------------------------------------------------------\n");
                printf("%-15s %-*s %5d€\n", isEng ? "Seats:" : "Bancos:",35 + sepecialCars(newCar.seats.option.option), newCar.seats.option.option, newCar.seats.price);
                printf("%-15s %-*s %5d€\n", isEng ? "Radio:" : "Radio:",35 + sepecialCars(newCar.radio.option.option), newCar.radio.option.option, newCar.radio.price);
                printf("%-15s %-*s %5d€\n", isEng ? "Dashboard:" : "Mostrador:",35 + sepecialCars(newCar.dashboard.option.option), newCar.dashboard.option.option, newCar.dashboard.price);
                printf("-------------------------------------------------------------\n");
                printf("%s %s                                                        \n", currentSelection == 0 ? ">" : " ", isEng ? "Go Back" : "Voltar atrás");
                printf("%s %s                                                        \n", currentSelection == 1 ? ">" : " ", isEng ? "Continue" : "Continuar");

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

        // configuracao extras, checkpoint
        while (1)
        {
            currentSelection = 0;
            // seletores extras
            while (1)
            {
                int selectExtras = menu(isEng ? "Extras":"Extras",extras, QUANT_OPT_EXTRAS,isEng,3);

                switch (selectExtras)
                {
                case 0:
                    currentSelection = 0;
                    currentSelection = partSelector(isEng ? "BodyKit" : "BodyKit", kit, QUANT_KIT, isEng,3);
                    newCar.kit = kit[currentSelection];
                    currentSelection = 0;
                    break;
                case 1:
                    currentSelection = 0;
                    currentSelection = partSelector(isEng ? "Motor" : "Motor", motor, QUANT_MOTOR, isEng,3);
                    newCar.motor = motor[currentSelection];
                    currentSelection = 1;
                    break;
                case 2:
                    currentSelection = 2;
                    break;
                }

                if (currentSelection == 2)
                {
                    // verificar se esta completo antes de avançar
                    if (newCar.motor.option.id == 0 || newCar.kit.option.id == 0)
                    {
                        system("cls");
                        printf(isEng ? "Please complete the configuration before moving forward" : "Por favor complete a configuração antes de continuar");
                        _getch();
                    }
                    else
                    {
                        break;
                    }
                }
            }
            currentSelection = 0;

            // sumario dos extras, permite voltar atras
            while (1)
            {
                
                system("cls");
                stage(isEng,3);
               
                printf("%s\n", isEng ? "Extras" : "Extras");
                printf("\n");
                printf("-------------------------------------------------------------\n");
                printf("%-15s %-*s %5d€\n", isEng ? "Bodykit:" : "Kit:",35 + sepecialCars(newCar.kit.option.option), newCar.kit.option.option, newCar.kit.price);
                printf("%-15s %-*s %5d€\n", isEng ? "Motor:" : "Motor:",35 + sepecialCars(newCar.motor.option.option), newCar.motor.option.option, newCar.motor.price);
                printf("-------------------------------------------------------------\n");
                printf("%s %s                                                        \n", currentSelection == 0 ? ">" : " ", isEng ? "Go Back" : "Voltar atrás");
                printf("%s %s                                                        \n", currentSelection == 1 ? ">" : " ", isEng ? "Continue" : "Continuar");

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
        // configuraçao completa

        // confirmaçao da encomenda e verificaçao do stock, permite alterar partes
        while (1)
        {
            int confirmation = checkStock(&newCar, isEng,4);
            if (confirmation == 1)
            {
                break;
            }
            else
            {
                currentSelection = 0;

                //alterar uma parte especifica
                while (1)
                {
                    
                    system("cls");
                    stage(isEng,4);
                    printf("\n");
                    printf("%s\n",isEng ? "Switch part":"Alterar");
                    printf("-----------------------------------\n");
                    for (int i = 0; i < QUANT_ALL_OPTS; i++)
                    {
                        printf("%s %s\n", currentSelection == i ? ">" : " ", allOptions[i].option);
                    }
                    printf("-----------------------------------\n");
                        printf("%s %s\n", currentSelection == 8 ? ">" : " ", isEng ? "Continue" : "Avançar");

                    int c = _getch();
                    if (c == 224)
                    {
                        c = _getch();
                        if (c == 72 && currentSelection > 0)
                        {
                            currentSelection--;
                        }
                        if (c == 80 && currentSelection < QUANT_ALL_OPTS)
                        {
                            currentSelection++;
                        }
                    }
                    else if (c == 13)
                    {
                        switch (currentSelection)
                        {
                        case 0:
                            currentSelection = 0;
                            currentSelection = partSelector(isEng ? "Color Selection" : "Escolha da cor", colors, QUANT_COLORS, isEng,4);
                            newCar.color = colors[currentSelection];
                            currentSelection = 0;
                            break;

                        case 1:
                            currentSelection = 0;
                            currentSelection = partSelector(isEng ? "Rim Selection" : "Escolha as jantes", rims, QUANT_RIMS, isEng,4);
                            newCar.rims = rims[currentSelection];
                            currentSelection = 1;
                            break;

                        case 2:
                            currentSelection = 0;
                            currentSelection = partSelector(isEng ? "Window Selection" : "Escolha as janelas", windows, QUANT_WINDOWS, isEng,4);
                            newCar.windows = windows[currentSelection];
                            currentSelection = 2;
                            break;

                        case 3:
                            currentSelection = 0;
                            currentSelection = partSelector(isEng ? "Seats" : "Bancos", seats, QUANT_SEATS, isEng,4);
                            newCar.seats = seats[currentSelection];
                            currentSelection = 3;
                            break;

                        case 4:
                            currentSelection = 0;
                            currentSelection = partSelector(isEng ? "Radio" : "Rádio", radio, QUANT_RADIO, isEng,4);
                            newCar.radio = radio[currentSelection];
                            currentSelection = 4;
                            break;

                        case 5:
                            currentSelection = 0;
                            currentSelection = partSelector(isEng ? "Dashboard" : "Mostrador", dashboard, QUANT_DASHBOARD, isEng,4);
                            newCar.dashboard = dashboard[currentSelection];
                            currentSelection = 5;
                            break;

                        case 6:
                            currentSelection = 0;
                            currentSelection = partSelector(isEng ? "BodyKit" : "BodyKit", kit, QUANT_KIT, isEng,4);
                            newCar.kit = kit[currentSelection];
                            currentSelection = 6;
                            break;

                        case 7:
                            currentSelection = 0;
                            currentSelection = partSelector(isEng ? "Motor" : "Motor", motor, QUANT_MOTOR, isEng,4);
                            newCar.motor = motor[currentSelection];
                            currentSelection = 7;
                            break;
                        }
                        if (currentSelection == 8)
                        {
                            break;
                        }
                    }
                }
            }
        }

        system("cls");
        // fazer pedido
        order(&newCar, isEng);
        currentSelection = 0;

        // mostra o numero da encomenda e pergunta se é para voltar ao inicio ou sair
        while (1)
        {
            system("cls");
            printf("%s %d\n", isEng ? "Order number" : "Encomenda número", newCar.id);
            printf("%s %s\n", currentSelection == 0 ? ">" : " ", isEng ? "Back to the begining" : "Voltar ao ínicio");
            printf("%s %s\n", currentSelection == 1 ? ">" : " ", isEng ? "Quit" : "Sair");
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
    return 0;
}