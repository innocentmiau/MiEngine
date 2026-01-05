#include "factory.h"
#include "../stb_image.h"

Factory::Factory(
    std::unordered_map<unsigned int, PhysicsComponent>& physicsComponents,
    std::unordered_map<unsigned int, RenderComponent>& renderComponents,
    std::unordered_map<unsigned int, TransformComponent>& transformComponents):
physicsComponents(physicsComponents),
renderComponents(renderComponents),
transformComponents(transformComponents) {
}

Factory::~Factory() {
    glDeleteBuffers(VBOs.size(), VBOs.data());
    glDeleteVertexArrays(VAOs.size(), VAOs.data());
    glDeleteTextures(textures.size(), textures.data());
}

unsigned int Factory::make_camera(glm::vec3 position, glm::vec3 eulers) {

    TransformComponent transform;
    transform.position = position;
    transform.eulers = eulers;

    transformComponents[entities_made] = transform;

    return entities_made++;
}

/// OBSOLETE, Used at the beginning for tests purposes. Contains a texture that no longer exists in the project.
/// @param position
/// @param eulers
/// @param eulerVelocity
void Factory::make_cube(glm::vec3 position, glm::vec3 eulers,
                        glm::vec3 eulerVelocity) {

	TransformComponent transform;
	transform.position = position;
	transform.eulers = eulers;
	transformComponents[entities_made] = transform;

	PhysicsComponent physics;
	physics.velocity = {0.0f, 0.0f, 0.0f};
	physics.eulerVelocity = eulerVelocity;
	physicsComponents[entities_made] = physics;
	
	RenderComponent render = make_cube_mesh({0.25f, 0.25f, 0.25f});
    // esta imagem já não existe no projeto, este código foi usado para testes iniciais.
	render.material = make_texture("../img/paper.jpg");
	renderComponents[entities_made++] = render;
}

void Factory::make_girl(glm::vec3 position, glm::vec3 eulers) {

	TransformComponent transform;
	transform.position = position;
	transform.eulers = eulers;
	transformComponents[entities_made] = transform;
	
    glm::mat4 preTransform = glm::mat4(1.0f);
	preTransform = glm::rotate(preTransform, 
        glm::radians(90.0f), { 1.0f, 0.0f, 0.0f });
    preTransform = glm::rotate(preTransform, 
        glm::radians(90.0f), { 0.0f, 1.0f, 0.0f });
	RenderComponent render = make_obj_mesh(
        "../models/girl.obj", preTransform);
	render.material = make_texture("../img/stargirl.png");
	renderComponents[entities_made++] = render;
}

void Factory::make_old_pc(glm::vec3 position, glm::vec3 eulers) {

    TransformComponent transform;
    transform.position = position;
    transform.eulers = eulers;
    transformComponents[entities_made] = transform;

    glm::mat4 preTransform = glm::mat4(1.0f);
    preTransform = glm::rotate(preTransform,
        glm::radians(90.0f), { 1.0f, 0.0f, 0.0f });
    preTransform = glm::rotate(preTransform,
        glm::radians(90.0f), { 0.0f, 1.0f, 0.0f });
    RenderComponent render = make_obj_mesh(
        "../models/old_pc.obj", preTransform);
    render.material = make_texture("../img/old_pc_test.jpg");
    renderComponents[entities_made++] = render;
}

void Factory::make_any_model(std::string objPath, std::string imgPath, glm::vec3 position, glm::vec3 eulers) {
    // Isto é para fazer qualquer modelo usando strings para paths
    TransformComponent transform;
    transform.position = position;
    transform.eulers = eulers;
    transformComponents[entities_made] = transform;

    glm::mat4 preTransform = glm::mat4(1.0f);
    preTransform = glm::rotate(preTransform,
        glm::radians(90.0f), { 1.0f, 0.0f, 0.0f });
    preTransform = glm::rotate(preTransform,
        glm::radians(90.0f), { 0.0f, 1.0f, 0.0f });
    const std::string fileObjPath = "../models/" + objPath;
    RenderComponent render = make_obj_mesh(
        fileObjPath.c_str(), preTransform);
    const std::string fileImgPath = "../img/" + imgPath;
    render.material = make_texture(fileImgPath.c_str());
    renderComponents[entities_made++] = render;
}

RenderComponent Factory::make_cube_mesh(glm::vec3 size) {

    float halfLength = size.x;
    float halfWidth = size.y;
    float halfHeight = size.z;

    std::vector<float> vertices = {
         halfLength,  halfWidth, -halfHeight, 1.0f, 1.0f,  0.0f,  0.0f, -1.0f,
         halfLength, -halfWidth, -halfHeight, 1.0f, 0.0f,  0.0f,  0.0f, -1.0f,
        -halfLength, -halfWidth, -halfHeight, 0.0f, 0.0f,  0.0f,  0.0f, -1.0f,
        -halfLength, -halfWidth, -halfHeight, 0.0f, 0.0f,  0.0f,  0.0f, -1.0f,
        -halfLength,  halfWidth, -halfHeight, 0.0f, 1.0f,  0.0f,  0.0f, -1.0f,
         halfLength,  halfWidth, -halfHeight, 1.0f, 1.0f,  0.0f,  0.0f, -1.0f,

        -halfLength, -halfWidth,  halfHeight, 0.0f, 0.0f,  0.0f,  0.0f,  1.0f,
         halfLength, -halfWidth,  halfHeight, 1.0f, 0.0f,  0.0f,  0.0f,  1.0f,
         halfLength,  halfWidth,  halfHeight, 1.0f, 1.0f,  0.0f,  0.0f,  1.0f,
         halfLength,  halfWidth,  halfHeight, 1.0f, 1.0f,  0.0f,  0.0f,  1.0f,
        -halfLength,  halfWidth,  halfHeight, 0.0f, 1.0f,  0.0f,  0.0f,  1.0f,
        -halfLength, -halfWidth,  halfHeight, 0.0f, 0.0f,  0.0f,  0.0f,  1.0f,

        -halfLength,  halfWidth,  halfHeight, 1.0f, 1.0f, -1.0f,  0.0f,  0.0f,
        -halfLength,  halfWidth, -halfHeight, 1.0f, 0.0f, -1.0f,  0.0f,  0.0f,
        -halfLength, -halfWidth, -halfHeight, 0.0f, 0.0f, -1.0f,  0.0f,  0.0f,
        -halfLength, -halfWidth, -halfHeight, 0.0f, 0.0f, -1.0f,  0.0f,  0.0f,
        -halfLength, -halfWidth,  halfHeight, 0.0f, 1.0f, -1.0f,  0.0f,  0.0f,
        -halfLength,  halfWidth,  halfHeight, 1.0f, 1.0f, -1.0f,  0.0f,  0.0f,

         halfLength, -halfWidth, -halfHeight, 0.0f, 0.0f,  1.0f,  0.0f,  0.0f,
         halfLength,  halfWidth, -halfHeight, 1.0f, 0.0f,  1.0f,  0.0f,  0.0f,
         halfLength,  halfWidth,  halfHeight, 1.0f, 1.0f,  1.0f,  0.0f,  0.0f,
         halfLength,  halfWidth,  halfHeight, 1.0f, 1.0f,  1.0f,  0.0f,  0.0f,
         halfLength, -halfWidth,  halfHeight, 0.0f, 1.0f,  1.0f,  0.0f,  0.0f,
         halfLength, -halfWidth, -halfHeight, 0.0f, 0.0f,  1.0f,  0.0f,  0.0f,

        -halfLength, -halfWidth, -halfHeight, 0.0f, 0.0f,  0.0f, -1.0f,  0.0f,
         halfLength, -halfWidth, -halfHeight, 1.0f, 0.0f,  0.0f, -1.0f,  0.0f,
         halfLength, -halfWidth,  halfHeight, 1.0f, 1.0f,  0.0f, -1.0f,  0.0f,
         halfLength, -halfWidth,  halfHeight, 1.0f, 1.0f,  0.0f, -1.0f,  0.0f,
        -halfLength, -halfWidth,  halfHeight, 0.0f, 1.0f,  0.0f, -1.0f,  0.0f,
        -halfLength, -halfWidth, -halfHeight, 0.0f, 0.0f,  0.0f, -1.0f,  0.0f,

         halfLength,  halfWidth,  halfHeight, 1.0f, 1.0f,  0.0f,  1.0f,  0.0f,
         halfLength,  halfWidth, -halfHeight, 1.0f, 0.0f,  0.0f,  1.0f,  0.0f,
        -halfLength,  halfWidth, -halfHeight, 0.0f, 0.0f,  0.0f,  1.0f,  0.0f,
        -halfLength,  halfWidth, -halfHeight, 0.0f, 0.0f,  0.0f,  1.0f,  0.0f,
        -halfLength,  halfWidth,  halfHeight, 0.0f, 1.0f,  0.0f,  1.0f,  0.0f,
         halfLength,  halfWidth,  halfHeight, 1.0f, 1.0f,  0.0f,  1.0f,  0.0f
    };

    unsigned int VAO;
    glGenVertexArrays(1, &VAO);
    VAOs.push_back(VAO);
    glBindVertexArray(VAO);

    unsigned int VBO;
    glGenBuffers(1, &VBO);
    VBOs.push_back(VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float),
        vertices.data(), GL_STATIC_DRAW);
    // Posição: 3 floats (x, y, z) - 32 bytes de stride, offset 0
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 32, (void*)0);
    glEnableVertexAttribArray(0);
    // Coordenadas de textura: 2 floats (u, v) - offset 12 bytes
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 32, (void*)12);
    glEnableVertexAttribArray(1);
    // Normais: 3 floats (nx, ny, nz) - offset 20 bytes
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 32, (void*)20);
    glEnableVertexAttribArray(2);

    RenderComponent record;
    record.VAO = VAO;
    record.vertexCount = 36;
    return record;
}

RenderComponent Factory::make_obj_mesh(
    const char* filepath, glm::mat4 preTransform) {

    std::vector<glm::vec3> positions;
    std::vector<glm::vec2> textureCoordinates;
    std::vector<glm::vec3> normals;
    std::vector<float> vertices;

    size_t vertexCount = 0;
    size_t texcoordCount = 0;
    size_t normalCount = 0;
    size_t triangleCount = 0;

    std::string line;
    std::vector<std::string> words;

    std::ifstream file;

    file.open(filepath);
    while (std::getline(file, line)) {

        words = split(line, " ");

        if (!words[0].compare("v")) {
            ++vertexCount;
        }

        else if (!words[0].compare("vt")) {
            ++texcoordCount;
        }

        else if (!words[0].compare("vn")) {
            ++normalCount;
        }

        else if (!words[0].compare("f")) {
            triangleCount += words.size() - 3;
        }
    }
    file.close();

    positions.reserve(vertexCount);
    textureCoordinates.reserve(texcoordCount);
    normals.reserve(normalCount);
    // Três vértices por triângulo, 8 floats por vértice (3 pos + 2 tex + 3 normal)
    vertices.reserve(triangleCount * 3 * 8);

    file.open(filepath);
    while (std::getline(file, line)) {

        words = split(line, " ");

        if (!words[0].compare("v")) {
            positions.push_back(read_vec3(words, preTransform, 1.0f));
        }

        else if (!words[0].compare("vt")) {
            textureCoordinates.push_back(read_vec2(words));
        }

        else if (!words[0].compare("vn")) {
            normals.push_back(read_vec3(words, preTransform, 0.0f));
        }

        else if (!words[0].compare("f")) {
            read_face(words, positions, textureCoordinates, normals, vertices);
        }
    }
    file.close();

    unsigned int VAO;
    glGenVertexArrays(1, &VAO);
    VAOs.push_back(VAO);
    glBindVertexArray(VAO);

    unsigned int VBO;
    glGenBuffers(1, &VBO);
    VBOs.push_back(VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float),
        vertices.data(), GL_STATIC_DRAW);
    // Posição: 3 floats (x, y, z) - 32 bytes de stride, offset 0
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 32, (void*)0);
    glEnableVertexAttribArray(0);
    // Coordenadas de textura: 2 floats (u, v) - offset 12 bytes
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 32, (void*)12);
    glEnableVertexAttribArray(1);
    // Normais: 3 floats (nx, ny, nz) - offset 20 bytes
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 32, (void*)20);
    glEnableVertexAttribArray(2);

    RenderComponent render;
    render.VAO = VAO;
    render.vertexCount = vertices.size() / 8;
    return render;
}

glm::vec3 Factory::read_vec3(std::vector<std::string> words,
    glm::mat4 preTransform, float wComponent) {
    return glm::vec3(
        preTransform
        * glm::vec4(std::stof(words[1]), std::stof(words[2]), std::stof(words[3]), wComponent)
    );
}

glm::vec2 Factory::read_vec2(std::vector<std::string> words) {
    return glm::vec2(std::stof(words[1]), std::stof(words[2]));
}

void Factory::read_face(std::vector<std::string> words,
    std::vector<glm::vec3>& positions, std::vector<glm::vec2>& textureCoordinates,
    std::vector<glm::vec3>& normals, std::vector<float>& vertices) {

    size_t triangleCount = words.size() - 3;

    for (size_t i = 0; i < triangleCount; ++i) {
        read_corner(words[1], positions, textureCoordinates, normals, vertices);
        read_corner(words[2 + i], positions, textureCoordinates, normals, vertices);
        read_corner(words[3 + i], positions, textureCoordinates, normals, vertices);
    }

}

void Factory::read_corner(std::string description,
    std::vector<glm::vec3>& positions, std::vector<glm::vec2>& textureCoordinates,
    std::vector<glm::vec3>& normals, std::vector<float>& vertices) {

    std::vector<std::string> indices = split(description, "/");

    // Posição do vértice (x, y, z) - índices no ficheiro OBJ começam em 1
    glm::vec3 position = positions[std::stol(indices[0]) - 1];
    vertices.push_back(position[0]);
    vertices.push_back(position[1]);
    vertices.push_back(position[2]);

    // Coordenadas de textura (u, v)
    glm::vec2 textureCoordinate = textureCoordinates[std::stol(indices[1]) - 1];
    vertices.push_back(textureCoordinate[0]);
    vertices.push_back(textureCoordinate[1]);

    // Vetor normal (nx, ny, nz) - usado para cálculo de iluminação
    glm::vec3 normal = normals[std::stol(indices[2]) - 1];
    vertices.push_back(normal[0]);
    vertices.push_back(normal[1]);
    vertices.push_back(normal[2]);

}

unsigned int Factory::make_texture(const char* filename) {

    int width, height, channels;
    // Inverte a imagem verticalmente para corresponder ao sistema de coordenadas do OpenGL
    stbi_set_flip_vertically_on_load(true);
	unsigned char* data = stbi_load(
        filename, &width, &height, &channels, STBI_rgb_alpha);

	// Cria o objeto de textura no OpenGL
    unsigned int texture;
	glGenTextures(1, &texture);
    textures.push_back(texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    // Carrega os dados da imagem para a GPU
    glTexImage2D(GL_TEXTURE_2D,
        0, GL_RGBA, width, height, 0,
        GL_RGBA, GL_UNSIGNED_BYTE, data);

    // Liberta os dados da imagem da memória (já estão na GPU)
	stbi_image_free(data);

    // Configura o sampler (repetição e filtragem da textura)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // Gera mipmaps para melhor qualidade quando a textura está distante
    glGenerateMipmap(GL_TEXTURE_2D);

    return texture;
}