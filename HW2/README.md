
## Сборка и запуск


g++  main.cpp Inventory.cpp Transport.cpp Things.cpp ServiceCenter.cpp Fleet.cpp -o 1
./1


## Команды
add scooter id name energy score - добавить электросамокат
add bike id name score - добавить велосипед
add ebike id name energy score - добавить электровелосипед
add helmet id name - добавить шлем
add dock id name energy - добавить докстанцию
add reflector id name - добавить светоотражатели
list - вывести весь автопарк отсортированый по id
energy - вывести сумарное колво потребляемой энергии
novice - вывести транспорт с оценкой => 6
count - колво всех предметов
count_novice - колво предметов с оценкой >=6
describe id - вывести описание по id
focus id - начать наблюдать за предметом
show_focus - вывести наблюдаемый предмет
remove id - удалить предмет по id
quit



## Наследование


InventoryItem
├── Transport
│   ├── Bike
│   ├── EScooter  (+ EnergyConsumer)
│   └── EBike     (+ EnergyConsumer)
├── Helmet
├── Dock          (+ EnergyConsumer)
└── Reflector


InventoryItem и EnergyConsumer — абстрактные классы с виртуальными деструкторами
Transport тоже абстрактный: наследники реализуют Describe().
Множественное наследование используется у EScooter, EBike, Dock
## Умные указатели

- unique_ptr<InventoryItem> единолично владеет предметом.
- shared_ptr<FleetEntry> хранится в реестре парка.(для weakptr)
- shared_ptr<const ModelSpec> позволяет самокатам с одинаковым именем модели использовать общую спецификацию.
- `weak_ptr<FleetEntry>` хранит фокус без продления жизни предмета.
  После удаления выбранного предмета `show_focus` выводит `expired`.


## Исключения

- FleetError — общий класс, наследуемый от базового класса применяется при повторяющемся ID,
  отсутствии предмета и переполнении реестра.
- `ChekRejected` — отказ техосмотра.
- `InvalidArguments` — неверная команда, аргументы или характеристики.

Транспорт проходит ServiceCenter::Check() перед добавлением.
Подстрока broken в имени без учёта регистра вызывает отказ.

## Операторы и шаблоны

- operator<< — вывод ID и имени;
- operator< — сравнение ID для сортировки;
- operator== — сравнение ID для проверки дубликатов.


- Registry<T, Cap> — шаблонный контейнер, вмещающий до Cap записей;
- SumEnergy — шаблонная функция, вызываемая из Fleet::TotalEnergy().

Парк использует реестр вместимостью 1000 предметов.

## Творческая часть

Добавлен предмет Reflector(светоотражалки) с командой add reflector.
Дополнительный отчёт count_novice считает транспорт для новичков.
Команда describe id выводит описание предмета по id.
