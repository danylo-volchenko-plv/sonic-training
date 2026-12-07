/**
  * @file
  * @brief
  */
/* vim: set noet ts=4 sw=4: */
/* include files */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "sai.h"
#include "sailag.h"

/* macro definitions */
#define on_err(message, errc) \
	{ \
		if (errc != SAI_STATUS_SUCCESS) { \
			fprintf(stderr, "%s:%d ERROR: %s [%d]\n", __FUNCTION__, __LINE__, message, status); \
			exit(errc); \
		} \
	}

/* type definitions */

/* function prototypes */
const char *test_profile_get_value(_In_ sai_switch_profile_id_t profile_id,
                                   _In_ const char             *variable);

int test_profile_get_next_value(_In_ sai_switch_profile_id_t profile_id,
                                _Out_ const char **variable, _Out_ const char **value);


/* variable declarations */
const service_method_table_t test_services = {
    test_profile_get_value,
    test_profile_get_next_value
};

/* function definitions */
const char *test_profile_get_value(_In_ sai_switch_profile_id_t profile_id,
                                   _In_ const char             *variable)
{
    return 0;
}

int test_profile_get_next_value(_In_ sai_switch_profile_id_t profile_id,
                                _Out_ const char **variable, _Out_ const char **value)
{
    return -1;
}

int main(void)
{
	sai_status_t      status;
	sai_lag_api_t    *lag_api;
	sai_switch_api_t *switch_api;

	sai_object_id_t   lag_oid[2];
	sai_object_id_t   lag_member_oid[4];
	sai_object_id_t   port_oid[32];

	sai_attribute_t   lag_attrs[2];
	sai_attribute_t   switch_attr;
	sai_attribute_t   get_attr;
	sai_object_id_t   port_list_buf[4];

	status = sai_api_initialize(0, &test_services);
	on_err("Failed to initialize SAI API", status);

	sai_api_query(SAI_API_SWITCH, (void**)&switch_api);
    status = switch_api->initialize_switch(0, "HW_ID", 0, NULL);

	switch_attr.id = SAI_SWITCH_ATTR_PORT_LIST;
	switch_attr.value.objlist.count = 32;
	switch_attr.value.objlist.list = port_oid;
	status = switch_api->get_switch_attribute(1, &switch_attr);
	on_err("Failed to get switch attribute", status);

    status = sai_api_query(SAI_API_LAG, (void**)&lag_api);
	on_err("Failed to query LAG API", status);

	/* Create LAG1, MEMBER 1 and 2 */
	status = lag_api->create_lag(&lag_oid[0], 0, NULL);
	on_err("Failed to create LAG", status);

	lag_attrs[0].id = SAI_LAG_MEMBER_ATTR_LAG_ID;
	lag_attrs[0].value.oid = lag_oid[0];
	lag_attrs[1].id = SAI_LAG_MEMBER_ATTR_PORT_ID;
	lag_attrs[1].value.oid = port_oid[0];
	status = lag_api->create_lag_member(&lag_member_oid[0], 2, lag_attrs);
	on_err("Failed to create LAG Member", status);

	lag_attrs[0].id = SAI_LAG_MEMBER_ATTR_LAG_ID;
	lag_attrs[0].value.oid = lag_oid[0];
	lag_attrs[1].id = SAI_LAG_MEMBER_ATTR_PORT_ID;
	lag_attrs[1].value.oid = port_oid[1];
	status = lag_api->create_lag_member(&lag_member_oid[1], 2, lag_attrs);
	on_err("Failed to create LAG Member", status);

	/* Create LAG2, MEMBER 3 and 4 */
	status = lag_api->create_lag(&lag_oid[1], 0, NULL);
	on_err("Failed to create LAG", status);

	lag_attrs[0].id = SAI_LAG_MEMBER_ATTR_LAG_ID;
	lag_attrs[0].value.oid = lag_oid[1];
	lag_attrs[1].id = SAI_LAG_MEMBER_ATTR_PORT_ID;
	lag_attrs[1].value.oid = port_oid[2];
	status = lag_api->create_lag_member(&lag_member_oid[2], 2, lag_attrs);
	on_err("Failed to create LAG Member", status);

	lag_attrs[0].id = SAI_LAG_MEMBER_ATTR_LAG_ID;
	lag_attrs[0].value.oid = lag_oid[1];
	lag_attrs[1].id = SAI_LAG_MEMBER_ATTR_PORT_ID;
	lag_attrs[1].value.oid = port_oid[3];
	status = lag_api->create_lag_member(&lag_member_oid[3], 2, lag_attrs);
	on_err("Failed to create LAG Member", status);

	/* Get */
	get_attr.id = SAI_LAG_ATTR_PORT_LIST;
	get_attr.value.objlist.count = 4;
	get_attr.value.objlist.list = port_list_buf;
	status = lag_api->get_lag_attribute(lag_oid[0], 1, &get_attr);
	on_err("Failed to get LAG#1 PORT_LIST", status);
	fprintf(stdout, "LAG#1 port list: \n");
	for (uint32_t idx = 0; idx < get_attr.value.objlist.count; idx++)
		fprintf(stdout, "\tPort ID: 0x%lX\n", get_attr.value.objlist.list[idx]);
	
	get_attr.id = SAI_LAG_ATTR_PORT_LIST;
	get_attr.value.objlist.count = 4;
	get_attr.value.objlist.list = port_list_buf;
	status = lag_api->get_lag_attribute(lag_oid[1], 1, &get_attr);
	on_err("Failed to get LAG#2 PORT_LIST", status);
	fprintf(stdout, "LAG#2 port list: \n");
	for (uint32_t idx = 0; idx < get_attr.value.objlist.count; idx++)
		fprintf(stdout, "\tPort ID: 0x%lX\n", get_attr.value.objlist.list[idx]);

	get_attr.id = SAI_LAG_MEMBER_ATTR_LAG_ID;
	status = lag_api->get_lag_member_attribute(lag_member_oid[0], 1, &get_attr);
	on_err("Failed to get LAG_MEMBER#1 LAG_ID", status);
	fprintf(stdout, "LAG_MEMBER#1 LAG_ID: 0x%lX\n", get_attr.value.oid);

	get_attr.id = SAI_LAG_MEMBER_ATTR_PORT_ID;
	status = lag_api->get_lag_member_attribute(lag_member_oid[2], 1, &get_attr);
	on_err("Failed to get LAG_MEMBER#3 PORT_ID", status);
	fprintf(stdout, "LAG_MEMBER#3 PORT_ID: 0x%lX\n", get_attr.value.oid);

	status = lag_api->remove_lag_member(lag_member_oid[1]);
	on_err("Failed to remove LAG_MEMBER#2", status);

	get_attr.id = SAI_LAG_ATTR_PORT_LIST;
	get_attr.value.objlist.count = 4;
	get_attr.value.objlist.list = port_list_buf;
	status = lag_api->get_lag_attribute(lag_oid[0], 1, &get_attr);
	on_err("Failed to get LAG#1 PORT_LIST", status);

	status = lag_api->remove_lag_member(lag_member_oid[2]);
	on_err("Failed to remove LAG_MEMBER#3", status);

	get_attr.id = SAI_LAG_ATTR_PORT_LIST;
	get_attr.value.objlist.count = 4;
	get_attr.value.objlist.list = port_list_buf;
	status = lag_api->get_lag_attribute(lag_oid[1], 1, &get_attr);
	on_err("Failed to get LAG#2 PORT_LIST", status);

	/* Remove */
	/* error is expected */
	status = lag_api->remove_lag(lag_oid[0]);
	if (status != SAI_STATUS_OBJECT_IN_USE)
		on_err("Removal of in-use object is legal", status);

	status = lag_api->remove_lag_member(lag_member_oid[0]);
	on_err("Failed to remove LAG_MEMBER#1", status);

	status = lag_api->remove_lag_member(lag_member_oid[3]);
	on_err("Failed to remove LAG_MEMBER#4", status);

	status = lag_api->remove_lag(lag_oid[1]);
	on_err("Failed to remove LAG#2", status);

	status = lag_api->remove_lag(lag_oid[0]);
	on_err("Failed to remove LAG#1", status);

	sai_api_uninitialize();
}
