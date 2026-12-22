/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emarcell <eliott.marcellin@gmail.fr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 16:57:55 by emarcell          #+#    #+#             */
/*   Updated: 2026/12/22 14:59:09 by emarcell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "MLX42/MLX42.h"
#include <stdio.h> // for puts
#include <stdlib.h> // for EXIT_FAILURE


#define WINDOW_WIDTH 1920
#define WINDOW_HEIGHT 1080

#define PIANO_WHITE_WIDTH 100
#define PIANO_BLACK_WIDTH 60
#define PIANO_WHITE_HEIGHT 500
#define PIANO_BLACK_HEIGHT 300
#define LINE 2

#define BLACK 0x000000FF
#define WHITE 0xFFFFFFFF

typedef struct s_mlx_handles
{
	mlx_t			*mlx;
	mlx_image_t		*img;
	mlx_texture_t	*tex;
}				t_var;

typedef struct s_integer_vector_2
{
	int	x;
	int	y;
}				t_v2;

void	draw_interface(t_var *var);
void	draw_piano(t_var *var);
void	draw_rectangle(mlx_image_t *img, t_v2 origin, t_v2 size, uint32_t color);

int	main(void)
{
	t_var	var = {0};

	var.mlx = mlx_init(WINDOW_WIDTH, WINDOW_HEIGHT, "piano-man", true);
	if (!var.mlx)
	{
		puts(mlx_strerror(mlx_errno));
		return(EXIT_FAILURE);
	}
	var.img = mlx_new_image(var.mlx, WINDOW_WIDTH, WINDOW_HEIGHT);
	if (!var.img)
	{
		mlx_close_window(var.mlx);
		puts(mlx_strerror(mlx_errno));
		return(EXIT_FAILURE);
	}
	draw_interface(&var);
	if (mlx_image_to_window(var.mlx, var.img, 0, 0) == -1)
	{
		mlx_close_window(var.mlx);
		puts(mlx_strerror(mlx_errno));
		return(EXIT_FAILURE);
	}
	mlx_loop(var.mlx);
	mlx_terminate(var.mlx);
}


//destroy image;
/*
	tex = mlx_load_png("./piano_pixelart.png");
	if (!tex)
	{
		printf("IM a failure");
		exit(1);
	}
*/

void	draw_interface(t_var *var)
{
	draw_piano(var);
}

void	draw_piano(t_var *var)
{
	int	piano_full_width = 7 * (PIANO_WHITE_WIDTH + LINE) + LINE;
	int	i;
	t_v2	origin = {0};
	t_v2	size = {piano_full_width, PIANO_WHITE_HEIGHT + 2 * LINE};

	draw_rectangle(var->img, origin, size, BLACK);//draw the back

	size = (t_v2){PIANO_WHITE_WIDTH, PIANO_WHITE_HEIGHT};
	i = -1;
	while (++i < 7)//draw white tiles
	{
		origin = (t_v2){(i * (PIANO_WHITE_WIDTH + LINE) + LINE), LINE};
		draw_rectangle(var->img, origin, size, WHITE);
		printf("%d\n", i);
	}

	size = (t_v2){PIANO_BLACK_WIDTH, PIANO_BLACK_HEIGHT};
	i = -1;
	while (++i < 7)//draw blacks
	{
		if (i != 0 && i != 7 && i != 3)// exclude Mi and Si
		{
			origin = (t_v2){i * (PIANO_WHITE_WIDTH + LINE) - PIANO_BLACK_WIDTH / 2,
								LINE};
			draw_rectangle(var->img, origin, size, BLACK);
		}
	}
}

void	draw_rectangle(mlx_image_t *img, t_v2 origin, t_v2 size, uint32_t color)
{
	int	x;
	int	y;

	size.x += origin.x;
	size.y += origin.y;
	y = origin.y - 1;
	while (++y < size.y)
	{
		x = origin.x - 1;
		while (++x < size.x)
			mlx_put_pixel(img, x, y, color);
	}
}
