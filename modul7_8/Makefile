# Derleyici ayarları
CXX = g++
CXXFLAGS = -Iinclude -Wall -std=c++11

# Klasör tanımları
SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = .
TARGET = KutuphaneProjesi

# Kaynak dosyaları bul (src klasöründeki tüm .cpp dosyaları)
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS = $(SOURCES:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

# Varsayılan hedef
all: $(TARGET)

# Çalıştırılabilir dosyayı oluştur
$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(BIN_DIR)/$(TARGET)

# Nesne dosyalarını oluştur
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@if not exist $(OBJ_DIR) mkdir $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Temizleme komutu (make clean ile çöp dosyaları silersin)
clean:
	rm -rf $(OBJ_DIR) $(TARGET)

.PHONY: all clean