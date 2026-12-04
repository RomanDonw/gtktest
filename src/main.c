#include <glad/gl.h>
#include <OGL.h>
#include <gtk/gtk.h>
#include <stdio.h>
#include <stddef.h>

#define DEFAULT_COLOR_R (float)1
#define DEFAULT_COLOR_G (float)1
#define DEFAULT_COLOR_B (float)1

static GLuint VAO, VBO, EBO, prog, u_color;
static float cr = DEFAULT_COLOR_R, cg = DEFAULT_COLOR_G, cb = DEFAULT_COLOR_B;
static GtkWidget *glarea, *sclred, *sclgreen, *sclblue;

static const char *vssource = ""
    "#version 330 core\n"

    "layout (location = 0) in vec2 pos;\n"

    "void main(void)\n"
    "{"
        "gl_Position = vec4(pos.x, pos.y, 0, 1);\n"
    "}"
;

static const char *fssource = ""
    "#version 330 core\n"

    "out vec4 FragmentColor;\n"

    "uniform vec3 color;\n"

    "void main(void)\n"
    "{\n"
        "FragmentColor = vec4(color, 1);\n"
    "}"
;

static const float vertices[] =
{
    -1, -1,
    0, 1,
    1, -1
};

static const unsigned int indices[] =
{
    0, 1, 2
};

static void c_initgl(GtkGLArea *area, gpointer userdata)
{
    gtk_gl_area_make_current(area);
    if (gtk_gl_area_get_error(area) != NULL) { puts("failed mark GtkGLArea context as current"); return; }

    int ver = gladLoadGL((void *)oglGetProcAddress);
    printf("Loaded OpenGL version: %d.%d.\nRequired OpenGL version: 3.3.\n",
        GLAD_VERSION_MAJOR(ver), GLAD_VERSION_MINOR(ver));
    if (ver < GLAD_MAKE_VERSION(3, 3)) return;

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), NULL);
    glEnableVertexAttribArray(0);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    prog = glCreateProgram();
    GLuint sh = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(sh, 1, &vssource, NULL);
    glCompileShader(sh);
    glAttachShader(prog, sh);

    sh = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(sh, 1, &fssource, NULL);
    glCompileShader(sh);
    glAttachShader(prog, sh);
    
    glLinkProgram(prog);

    glUseProgram(prog);
    u_color = glGetUniformLocation(prog, "color");
}

static void c_resizegl(GtkGLArea *area, gint width, gint height, gpointer userdata)
{ glViewport(0, 0, width, height); }

static gboolean c_rendergl(GtkGLArea *area, GdkGLContext *ctx)
{
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(prog);
    glUniform3f(u_color, cr, cg, cb);

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, sizeof(indices) / sizeof(*indices), GL_UNSIGNED_INT, NULL);
    glBindVertexArray(0);

    return TRUE;
}

static void setwidgexpand(GtkWidget *widget)
{
    gtk_widget_set_hexpand(widget, TRUE);
    gtk_widget_set_vexpand(widget, TRUE);
}

static gboolean c_setcolorfloat(GtkRange *self, GtkScrollType *stype, gdouble value, gpointer userdata)
{
    *((float *)userdata) = value;
    gtk_gl_area_queue_render(GTK_GL_AREA(glarea));
    return FALSE;
}

static void c_resetcolors(GtkButton *btn, gpointer userdata)
{
    cr = DEFAULT_COLOR_R;
    cg = DEFAULT_COLOR_G;
    cb = DEFAULT_COLOR_B;

    gtk_range_set_value(GTK_RANGE(sclred), DEFAULT_COLOR_R);
    gtk_range_set_value(GTK_RANGE(sclgreen), DEFAULT_COLOR_G);
    gtk_range_set_value(GTK_RANGE(sclblue), DEFAULT_COLOR_B);

    gtk_gl_area_queue_render(GTK_GL_AREA(glarea));
}

static void c_activate(GtkApplication *app, gpointer userdata)
{
    GtkWindow *win = GTK_WINDOW(gtk_application_window_new(app));
    gtk_window_set_title(win, "GTK Window");

    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 5);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 5);
    gtk_window_set_child(win, grid);

    glarea = gtk_gl_area_new();
    setwidgexpand(glarea);
    gtk_gl_area_set_required_version(GTK_GL_AREA(glarea), 3, 3);
    g_signal_connect(glarea, "resize", G_CALLBACK(c_resizegl), NULL);
    g_signal_connect(glarea, "render", G_CALLBACK(c_rendergl), NULL);
    g_signal_connect(glarea, "realize", G_CALLBACK(c_initgl), NULL);
    gtk_grid_attach(GTK_GRID(grid), glarea, 0, 0, 9, 10);

    GtkBox *side = GTK_BOX(gtk_box_new(GTK_ORIENTATION_VERTICAL, 10));
    gtk_widget_set_margin_top(GTK_WIDGET(side), 10);
    gtk_widget_set_margin_bottom(GTK_WIDGET(side), 10);
    gtk_widget_set_margin_start(GTK_WIDGET(side), 10);
    gtk_widget_set_margin_end(GTK_WIDGET(side), 10);
    gtk_grid_attach(GTK_GRID(grid), GTK_WIDGET(side), 9, 0, 1, 10);

    GtkWidget *btn = gtk_button_new_with_label("Reset colors to defaults");
    g_signal_connect(btn, "clicked", G_CALLBACK(c_resetcolors), NULL);
    gtk_box_append(side, btn);

    gtk_box_append(side, gtk_label_new("Red channel: "));
    sclred = gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 0, 1, 0.001);
    gtk_range_set_value(GTK_RANGE(sclred), cr);
    gtk_scale_set_draw_value(GTK_SCALE(sclred), TRUE);
    g_signal_connect(sclred, "change-value", G_CALLBACK(c_setcolorfloat), &cr);
    gtk_box_append(side, sclred);

    gtk_box_append(side, gtk_label_new("Green channel: "));
    sclgreen = gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 0, 1, 0.001);
    gtk_range_set_value(GTK_RANGE(sclgreen), cg);
    gtk_scale_set_draw_value(GTK_SCALE(sclgreen), TRUE);
    g_signal_connect(sclgreen, "change-value", G_CALLBACK(c_setcolorfloat), &cg);
    gtk_box_append(side, sclgreen);

    gtk_box_append(side, gtk_label_new("Blue channel: "));
    sclblue = gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 0, 1, 0.001);
    gtk_range_set_value(GTK_RANGE(sclblue), cb);
    gtk_scale_set_draw_value(GTK_SCALE(sclblue), TRUE);
    g_signal_connect(sclblue, "change-value", G_CALLBACK(c_setcolorfloat), &cb);
    gtk_box_append(side, sclblue);

    gtk_window_present(win);
}

static GLogWriterOutput c_dummylogwriter(void) { return G_LOG_WRITER_HANDLED; }

int main(void)
{
    g_log_set_writer_func((void *)c_dummylogwriter, NULL, NULL);
    gtk_init();
    GtkApplication *app = gtk_application_new("ru.evolationstudios.gtktest", G_APPLICATION_DEFAULT_FLAGS);

    g_log_set_debug_enabled(FALSE);

    g_signal_connect(app, "activate", G_CALLBACK(c_activate), NULL);
    g_application_run(G_APPLICATION(app), 0, NULL);
    g_object_unref(app);

    return 0;
}
